#include "UIClient.h"
#include <QDesktopServices>
#include <QUrl>
#include <QThread>
#include "data.h"
#include <QDebug>
#include "app.h"
#include "md.h"
#include "ts.h"
#include "td.h"
#include "util_log.h"

// 静态实例变量
CUIClient *CUIClient::s_instance = nullptr;

CUIClient::CUIClient(QObject *parent)
    : QObject(parent),
      m_currentBalance(0.0),
      m_availableBalance(0.0),
      m_withdrawableBalance(0.0)
{
    // 构造函数实现
    // 设置单例实例
    s_instance = this;
    // 不在构造函数中调用init()，而是在信号和槽连接之后手动调用
}

CUIClient::~CUIClient()
{
    // 析构函数实现，释放配置模型映射中的对象
    qDeleteAll(m_configMap);
    m_configMap.clear();
}

void CUIClient::init()
{
    // 初始化函数，从data目录读取配置文件
    QDir dataDir("./data");
    if (!dataDir.exists()) {
        qDebug() << "data目录不存在，创建目录...";
        if (!dataDir.mkpath(".")) {
            qWarning() << "无法创建data目录";
            return;
        }
    }
    
    // 设置过滤条件，只读取.conf文件
    QStringList filters;
    filters << "*.conf";
    dataDir.setNameFilters(filters);
    
    // 获取所有.conf文件
    QStringList fileList = dataDir.entryList(filters, QDir::Files);
    
    qDebug() << "发现" << fileList.size() << "个配置文件";
    
    // 加载每个配置文件
    foreach (const QString &fileName, fileList) {
        QString filePath = dataDir.filePath(fileName);
        ConfigModel *config = loadConfigFromFile(filePath);
        if (config) {
            m_configMap[config->stockCode()] = config;
            qDebug() << "加载配置文件成功：" << fileName;
        } else {
            qWarning() << "加载配置文件失败：" << fileName;
        }
    }
    
    qDebug() << "初始化完成，共加载" << m_configMap.size() << "个配置";

    // 初始化运行信息映射
    for (auto it = m_configMap.begin(); it != m_configMap.end(); ++it) {
        ConfigModel *config = it.value();
        // 创建运行信息对象，使用默认值初始化其他字段
        UICThostFtdcTSRunInfoField item(config->stockCode(), config->stockName(), "未启动", 0.0, 0, 0, 0, 0.0);
        m_runinfoMap[it.key()] = item;
    }
    
    // 发送运行信息数据就绪信号
    qDebug() << "发送数据信号[debug] " << m_runinfoMap.size() << "个";
    emit runInfoDataReady(m_runinfoMap);

    // 注册订单和成交数据更新回调
    RegisterOrderUpdatedCallback([](const char *orderTime, const char *symbol, const char *side,
                                     double price, int orderQty, int cumQty, int leavesQty,
                                     const char *orderStatus, int64_t clientOrderId, int64_t orderId) {
        if (s_instance) {
            s_instance->onOrderUpdated(
                QString::fromUtf8(orderTime),
                QString::fromUtf8(symbol),
                QString::fromUtf8(side),
                price, orderQty, cumQty, leavesQty,
                QString::fromUtf8(orderStatus), clientOrderId, orderId
            );
        }
    });

    RegisterTradeUpdatedCallback([](const char *tradeTime, const char *symbol, const char *side,
                                      double lastPx, int lastQty, int cumQty, double tradeAmt) {
        if (s_instance) {
            s_instance->onTradeUpdated(
                QString::fromUtf8(tradeTime),
                QString::fromUtf8(symbol),
                QString::fromUtf8(side),
                lastPx, lastQty, cumQty, tradeAmt
            );
        }
    });

    RegisterPositionUpdatedCallback([](const char *symbol, const char *securityAccount,
                                       int availableQty, int lastestQty, int frozenQty,
                                       double costPrice, double profitAndLoss, double marketValue) {
        if (s_instance) {
            s_instance->onPositionUpdated(
                QString::fromUtf8(symbol),
                QString::fromUtf8(securityAccount),
                availableQty, lastestQty, frozenQty,
                costPrice, profitAndLoss, marketValue
            );
        }
    });

    RegisterAccountCashUpdatedCallback([](int requestId, int account, double currentBalance,
                                           double availableBalance, double withdrawableBalance) {
        if (s_instance) {
            s_instance->onAccountCashUpdated(
                requestId, account, currentBalance, availableBalance, withdrawableBalance
            );
        }
    });

    RegisterBalanceUpdatedCallback([](int account, double initialBalance, double availableBalance,
                                         double hKAvailableBalance, double marketValue, double totalAsset,
                                         double cashAsset, double withdrawableBalance, double margin,
                                         double availableMargin, double usedMarginByCombStrategy,
                                         double normalBorrowingCash, double specialBorrowingCash) {
        if (s_instance) {
            s_instance->onBalanceUpdated(
                account, initialBalance, availableBalance, hKAvailableBalance,
                marketValue, totalAsset, cashAsset, withdrawableBalance,
                margin, availableMargin, usedMarginByCombStrategy,
                normalBorrowingCash, specialBorrowingCash
            );
        }
    });

    qDebug() << "初始化完成，" << m_runinfoMap.size() << "个";
    
    std::thread thread_th([]() {
		int argc = 0;
        char* argv[] = {nullptr};
        app_main(argc, argv);
		});
    thread_th.detach();
    
    qDebug() << "准备将配置数据初始化到CTSManager...";
    
    // 等待CTSManager初始化完成（app_main线程内部会延迟5秒调用init_ts()）
    for (int i = 0; i < 10; ++i) {
        QThread::sleep(1);
        CTSManager* tempManager = CTSManager::instance();
        if (tempManager) {
            qDebug() << "CTSManager实例已创建，等待时间：" << i + 1 << "秒";
            break;
        } else {
            qDebug() << "CTSManager实例未创建，继续等待...（" << i + 1 << "/10秒）";
        }
    }
    
    // 将配置数据初始化到CTSManager
    qDebug() << "开始将配置数据初始化到交易系统...";
    CTSManager* ctsManager = CTSManager::instance();
    if (ctsManager) {
        qDebug() << "获取CTSManager实例成功，开始初始化配置数据...";
        qDebug() << "共有" << m_configMap.size() << "个配置需要初始化";
        
        // 遍历所有配置
        for (auto it = m_configMap.begin(); it != m_configMap.end(); ++it) {
            ConfigModel* configModel = it.value();
            QString stockCode = configModel->stockCode();
            QString stockName = configModel->stockName();
            
            qDebug() << "处理配置：" << stockCode << " - " << stockName;
            
            // 将ConfigModel转换为CTSConfig
            CTSConfig ctsConfig;
            memset(&ctsConfig, 0, sizeof(CTSConfig));
            
            // 基本信息
            strcpy(ctsConfig.m_stockCode, stockCode.toStdString().c_str());
            strcpy(ctsConfig.m_stockName, stockName.toStdString().c_str());
            ctsConfig.m_maxAmount = configModel->maxAmount().toDouble();
            ctsConfig.m_maxTimes = configModel->maxTimes().toInt();
            
            // 策略设置
            ctsConfig.m_copyStrategy = configModel->copyStrategy();
            ctsConfig.m_boardStrategy = configModel->boardStrategy();
            ctsConfig.m_boardAmount = configModel->boardAmount().toDouble();
            ctsConfig.m_boardMinVolume = 500.0; // 默认500万元最小封单金额
            
            ctsConfig.m_sweepStrategy = configModel->sweepStrategy();
            ctsConfig.m_sweepAmount = configModel->sweepAmount().toDouble();
            ctsConfig.m_sweepBuy1Price = 0.995; // 默认涨停价的99.5%
            
            ctsConfig.m_cancelStrategy = configModel->cancelStrategy();
            ctsConfig.m_cancelAmount = configModel->cancelAmount().toDouble();
            ctsConfig.m_cancelDelay = 200; // 默认200毫秒撤单延迟
            ctsConfig.m_cancelTimeout = configModel->condition1() ? configModel->condition1Time().toInt() : 5000; // 默认5000毫秒
            ctsConfig.m_cancelDropPercent = configModel->condition1() ? configModel->condition1Percent().toDouble() : 25.0; // 默认25%
            ctsConfig.m_cancelMinVolume = configModel->condition2() ? configModel->condition2Amount().toDouble() : 500.0; // 默认500万元
            
            // 其他配置
            ctsConfig.m_delayTime = configModel->delayTime().toInt();
            ctsConfig.m_condition1 = configModel->condition1();
            ctsConfig.m_condition2 = configModel->condition2();
            ctsConfig.m_condition3 = configModel->condition3();
            
            // 添加到CTSManager
            std::string symbol = stockCode.toStdString();
            ctsManager->addConfig(symbol, ctsConfig);
            qInfo() << "配置已初始化到交易系统: " << stockCode;
        }
        
        // 验证配置是否成功添加
        qDebug() << "配置数据初始化完成，验证配置数量...";
        // 这里可以添加验证代码，例如检查CTSManager中的配置数量是否与m_configMap一致
    } else {
        qWarning() << "无法获取CTSManager实例，配置数据初始化失败！";
        qWarning() << "请检查CTSManager的初始化流程是否正确";
    }
    qDebug() << "配置数据初始化到交易系统完成";
    
   
}

ConfigModel* CUIClient::loadConfigFromFile(const QString &filePath)
{
    // 从配置文件加载配置
    QSettings settings(filePath, QSettings::IniFormat);
    
    // 创建配置模型
    ConfigModel *config = new ConfigModel(this);
    
    // 读取基本信息
    settings.beginGroup("股票基本信息");
    config->setStockCode(settings.value("stockCode").toString());
    config->setStockName(settings.value("stockName").toString());
    config->setMaxAmount(settings.value("maxAmount").toString());
    config->setMaxTimes(settings.value("maxTimes").toString());
    settings.endGroup();
    
    // 读取个股买入策略
    settings.beginGroup("个股买入策略");
    config->setCopyStrategy(settings.value("copyStrategy").toBool());
    settings.endGroup();
    
    // 读取排板策略
    settings.beginGroup("排板策略");
    config->setBoardStrategy(settings.value("boardStrategy").toBool());
    config->setBoardAmount(settings.value("boardAmount").toString());
    settings.endGroup();
    
    // 读取扫板策略
    settings.beginGroup("扫板策略");
    config->setSweepStrategy(settings.value("sweepStrategy").toBool());
    config->setSweepAmount(settings.value("sweepAmount").toString());
    settings.endGroup();
    
    // 读取撤买策略
    settings.beginGroup("撤买策略");
    config->setCancelStrategy(settings.value("cancelStrategy").toBool());
    config->setCancelAmount(settings.value("cancelAmount").toString());
    settings.endGroup();
    
    // 读取个股撤单策略
    settings.beginGroup("个股撤单策略");
    config->setDelayTime(settings.value("delayTime").toString());
    settings.endGroup();
    
    // 读取条件1
    settings.beginGroup("条件1");
    config->setCondition1(settings.value("condition1").toBool());
    config->setCondition1Time(settings.value("condition1Time").toString());
    config->setCondition1Percent(settings.value("condition1Percent").toString());
    settings.endGroup();
    
    // 读取条件2
    settings.beginGroup("条件2");
    config->setCondition2(settings.value("condition2").toBool());
    config->setCondition2Amount(settings.value("condition2Amount").toString());
    settings.endGroup();
    
    // 读取条件3
    settings.beginGroup("条件3");
    config->setCondition3(settings.value("condition3").toBool());
    settings.endGroup();
    
    return config;
}

CUIClient *CUIClient::instance()
{
    return s_instance;
}

void CUIClient::onMarketDataUpdatedCallback(const char *code, double change)
{
    // 将C++回调转换为Qt信号
    if (s_instance) {
        emit s_instance->marketDataUpdated(QString(code), change);
    }
}

void CUIClient::openLocalDirectory(const QString &path)
{
    // 使用QDesktopServices打开本地文件夹目录
    const QString logPath = path + "/log";
    QUrl url = QUrl::fromLocalFile(logPath);
    QDesktopServices::openUrl(url);
}

QString CUIClient::getStockNameByCode(const QString &stockCode)
{
    // 转换QString为std::string
    std::string code = stockCode.toStdString();
    
    // 从全局数据中获取股票信息
    CHSNsqSecuInstrumentStaticInfoField* instrument = GetInstrumentData(code);
    
    // 如果找到股票信息，返回股票名称
    if (instrument != nullptr) {
        // 使用QString::fromLocal8Bit将GBK编码转换为UTF8格式
        return QString::fromLocal8Bit(instrument->InstrumentName);
    }
    
    // 如果没有找到，返回空字符串
    return QString();
}

void CUIClient::startStrategy(const QStringList &stockCodes)
{
    // 启动策略的实现
    qDebug() << "启动策略，选中的股票代码：" << stockCodes;
    
    // 遍历每个要启动的股票代码
    foreach (const QString &stockCode, stockCodes) {
        // 检查该股票是否存在
        if (m_runinfoMap.contains(stockCode)) {
            // 获取当前运行信息
            UICThostFtdcTSRunInfoField &runInfo = m_runinfoMap[stockCode];
            
            // 如果已经在运行中，则什么也不做
            if (runInfo.status() != "运行中") {
                // 切换状态为运行中
                runInfo.setStatus("运行中");
                qDebug() << "股票" << stockCode << "状态已切换为运行中";
                
                // 发送更新信号，通知界面更新
                emit updateStock(runInfo);

                // 发送给策略
                CTSActionData action;
                strcpy(action.symbol, stockCode.toStdString().c_str());
                strcpy(action.action, "start");
                queue_push(&action);
            } else {
                qDebug() << "股票" << stockCode << "已经在运行中，无需操作";
            }
        } else {
            qWarning() << "股票" << stockCode << "不存在，无法启动";
        }
    }
}

void CUIClient::stopStrategy(const QStringList &stockCodes)
{
    // 停止策略的实现
    qDebug() << "停止策略，选中的股票代码：" << stockCodes;
    
    // 遍历每个要停止的股票代码
    foreach (const QString &stockCode, stockCodes) {
        // 检查该股票是否存在
        if (m_runinfoMap.contains(stockCode)) {
            // 获取当前运行信息
            UICThostFtdcTSRunInfoField &runInfo = m_runinfoMap[stockCode];
            
            // 如果在运行中，则切换为停止状态
            if (runInfo.status() == "运行中") {
                // 切换状态为停止
                runInfo.setStatus("已停止");
                qDebug() << "股票" << stockCode << "状态已切换为已停止";
                
                // 发送更新信号，通知界面更新
                emit updateStock(runInfo);

                // 发送给策略
                CTSActionData action;
                strcpy(action.symbol, stockCode.toStdString().c_str());
                strcpy(action.action, "stop");
                queue_push(&action);
            } else {
                qDebug() << "股票" << stockCode << "不在运行中，无需操作";
            }
        } else {
            qWarning() << "股票" << stockCode << "不存在，无法停止";
        }
    }
}

void CUIClient::cancelOrder(const QStringList &stockCodes)
{
    // 撤单的实现
    qDebug() << "撤单，选中的股票代码：" << stockCodes;
}

void CUIClient::onMarketDataUpdated(const QString &code, double change)
{
    // 更新股票模型中的涨跌幅数据
    if (m_runinfoMap.contains(code)) {
        UICThostFtdcTSRunInfoField &runInfo = m_runinfoMap[code];
        runInfo.setChange(change);
        // 发送更新信号，通知界面更新
        emit updateStock(runInfo);
    }
}

void CUIClient::deleteStrategy(const QStringList &stockCodes)
{
    // 删除策略的实现
    qDebug() << "删除策略，选中的股票代码：" << stockCodes;
    
    // 遍历每个要删除的股票代码
    foreach (const QString &stockCode, stockCodes) {
        // 检查该股票是否存在
        if (m_runinfoMap.contains(stockCode)) {
            // 检查股票状态，如果是运行中则不能删除
            const UICThostFtdcTSRunInfoField &runInfo = m_runinfoMap[stockCode];
            if (runInfo.status() == "运行中") {
                qWarning() << "股票" << stockCode << "正在运行中，无法删除";
                continue;
            }
            
            // 删除配置文件
            QString fileName = "./data/" + stockCode + ".conf";
            QFile file(fileName);
            if (file.exists()) {
                if (file.remove()) {
                    qInfo() << "配置文件已删除：" << fileName;
                } else {
                    qWarning() << "删除配置文件失败：" << fileName;
                }
            }
            
            // 从m_configMap中删除
            if (m_configMap.contains(stockCode)) {
                delete m_configMap[stockCode];
                m_configMap.remove(stockCode);
                qDebug() << "从m_configMap中删除股票：" << stockCode;
            }
            
            // 从m_runinfoMap中删除
            m_runinfoMap.remove(stockCode);
            qDebug() << "从m_runinfoMap中删除股票：" << stockCode;
            
            // 发送删除股票信号
            emit deleteStock(stockCode);
            qDebug() << "发送删除股票信号：" << stockCode;
        } else {
            qWarning() << "股票" << stockCode << "不存在，无法删除";
        }
    }
}

void CUIClient::saveAndApplyStrategy(ConfigModel *configModel)
{
    // 保存并应用策略的实现
    qDebug() << "保存并应用策略：";
    qDebug() << "股票代码：" << configModel->stockCode();
    qDebug() << "股票名称：" << configModel->stockName();
    qDebug() << "最大数量：" << configModel->maxAmount();
    qDebug() << "最大次数：" << configModel->maxTimes();
    qDebug() << "复制策略：" << configModel->copyStrategy();
    qDebug() << "压板策略：" << configModel->boardStrategy();
    qDebug() << "压板数量：" << configModel->boardAmount();
    qDebug() << "扫板策略：" << configModel->sweepStrategy();
    qDebug() << "扫板数量：" << configModel->sweepAmount();
    qDebug() << "撤单策略：" << configModel->cancelStrategy();
    qDebug() << "撤单数量：" << configModel->cancelAmount();
    qDebug() << "延迟时间：" << configModel->delayTime();
    qDebug() << "条件1：" << configModel->condition1();
    qDebug() << "条件1时间：" << configModel->condition1Time();
    qDebug() << "条件1百分比：" << configModel->condition1Percent();
    qDebug() << "条件2：" << configModel->condition2();
    qDebug() << "条件2数量：" << configModel->condition2Amount();
    qDebug() << "条件3：" << configModel->condition3();
    
    // 保存策略配置到文件（原ConfigModel::saveConfig()的实现）
    // 创建data目录
    QDir dataDir(".");
    if (!dataDir.exists("data")) {
        if (!dataDir.mkpath("data")) {
            qWarning() << "无法创建data目录";
            return;
        }
    }
    
    // 构建配置文件路径
    QString fileName = "./data/" + configModel->stockCode() + ".conf";
    
    // 创建文件对象
    QFile file(fileName);
    
    // 打开文件用于写入
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "无法打开配置文件进行写入: " << fileName;
        return;
    }
    
    // 创建文本流
    QTextStream stream(&file);
    
    // 写入配置文件头
    stream << "# 股票交易策略配置文件\n";
    stream << "# 生成时间: " << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << "\n";
    stream << "# 股票代码: " << configModel->stockCode() << "\n";
    stream << "# 股票名称: " << configModel->stockName() << "\n\n";
    
    // 股票基本信息
    stream << "[股票基本信息]\n";
    stream << "stockCode=" << configModel->stockCode() << "\n";
    stream << "stockName=" << configModel->stockName() << "\n";
    stream << "maxAmount=" << configModel->maxAmount() << "\n";
    stream << "maxTimes=" << configModel->maxTimes() << "\n\n";
    
    // 个股买入策略
    stream << "[个股买入策略]\n";
    stream << "copyStrategy=" << (configModel->copyStrategy() ? "true" : "false") << "\n\n";
    
    // 排板策略
    stream << "[排板策略]\n";
    stream << "boardStrategy=" << (configModel->boardStrategy() ? "true" : "false") << "\n";
    stream << "boardAmount=" << configModel->boardAmount() << "\n\n";
    
    // 扫板策略
    stream << "[扫板策略]\n";
    stream << "sweepStrategy=" << (configModel->sweepStrategy() ? "true" : "false") << "\n";
    stream << "sweepAmount=" << configModel->sweepAmount() << "\n\n";
    
    // 撤买策略
    stream << "[撤买策略]\n";
    stream << "cancelStrategy=" << (configModel->cancelStrategy() ? "true" : "false") << "\n";
    stream << "cancelAmount=" << configModel->cancelAmount() << "\n\n";
    
    // 个股撤单策略
    stream << "[个股撤单策略]\n";
    stream << "delayTime=" << configModel->delayTime() << "\n\n";
    
    // 条件1
    stream << "[条件1]\n";
    stream << "condition1=" << (configModel->condition1() ? "true" : "false") << "\n";
    stream << "condition1Time=" << configModel->condition1Time() << "\n";
    stream << "condition1Percent=" << configModel->condition1Percent() << "\n\n";
    
    // 条件2
    stream << "[条件2]\n";
    stream << "condition2=" << (configModel->condition2() ? "true" : "false") << "\n";
    stream << "condition2Amount=" << configModel->condition2Amount() << "\n\n";
    
    // 条件3
    stream << "[条件3]\n";
    stream << "condition3=" << (configModel->condition3() ? "true" : "false") << "\n";
    
    // 关闭文件
    file.close();
    
    qInfo() << "策略配置已保存到: " << fileName;

    m_configMap[configModel->stockCode()] = configModel;
    
    // 更新m_runinfoMap中的股票信息
    QString stockCode = configModel->stockCode();
    QString stockName = configModel->stockName();
    
    // 检查m_runinfoMap中是否已有该股票的信息
    if (m_runinfoMap.contains(stockCode)) {
        // 更新现有股票的信息
        UICThostFtdcTSRunInfoField &runInfo = m_runinfoMap[stockCode];
        runInfo.setName(stockName);
        // 发送单个运行信息更新信号
        emit updateStock(runInfo);
    } else {
        // 添加新股票的信息
        UICThostFtdcTSRunInfoField newRunInfo(stockCode, stockName, "未启动", 0.0, 0, 0, 0, 0.0);
        m_runinfoMap[stockCode] = newRunInfo;
        // 发送单个运行信息更新信号
        emit updateStock(newRunInfo);
    }
    
    // 将ConfigModel转换为CTSConfig并传递给CTSManager
    CTSConfig ctsConfig;
    memset(&ctsConfig, 0, sizeof(CTSConfig));
    
    // 基本信息
    strcpy(ctsConfig.m_stockCode, stockCode.toStdString().c_str());
    strcpy(ctsConfig.m_stockName, stockName.toStdString().c_str());
    ctsConfig.m_maxAmount = configModel->maxAmount().toDouble();
    ctsConfig.m_maxTimes = configModel->maxTimes().toInt();
    
    // 策略设置
    ctsConfig.m_copyStrategy = configModel->copyStrategy();
    ctsConfig.m_boardStrategy = configModel->boardStrategy();
    ctsConfig.m_boardAmount = configModel->boardAmount().toDouble();
    ctsConfig.m_boardMinVolume = ctsConfig.m_boardAmount; // 默认500万元最小封单金额
    
    ctsConfig.m_sweepStrategy = configModel->sweepStrategy();
    ctsConfig.m_sweepAmount = configModel->sweepAmount().toDouble();
    ctsConfig.m_sweepBuy1Price = 0.995; // 默认涨停价的99.5%
    
    ctsConfig.m_cancelStrategy = configModel->cancelStrategy();
    ctsConfig.m_cancelAmount = configModel->cancelAmount().toDouble();
    ctsConfig.m_cancelDelay = 200; // 默认200毫秒撤单延迟
    ctsConfig.m_cancelTimeout = configModel->condition1() ? configModel->condition1Time().toInt() : 5000; // 默认5000毫秒
    ctsConfig.m_cancelDropPercent = configModel->condition1() ? configModel->condition1Percent().toDouble() : 25.0; // 默认25%
    ctsConfig.m_cancelMinVolume = configModel->condition2() ? configModel->condition2Amount().toDouble() : 500.0; // 默认500万元
    
    // 其他配置
    ctsConfig.m_delayTime = configModel->delayTime().toInt();
    ctsConfig.m_condition1 = configModel->condition1();
    ctsConfig.m_condition2 = configModel->condition2();
    ctsConfig.m_condition3 = configModel->condition3();
    
    // 获取CTSManager实例并更新配置
    CTSManager* ctsManager = CTSManager::instance();
    if (ctsManager) {
        std::string symbol = stockCode.toStdString();
        ctsManager->updateConfig(symbol, ctsConfig);
        qInfo() << "策略配置已应用到交易系统: " << stockCode;
    }
}

ConfigModel* CUIClient::getConfigByCode(const QString &stockCode)
{
    // 根据股票代码从配置映射中获取配置信息
    if (m_configMap.contains(stockCode)) {
        return m_configMap[stockCode];
    }
    return nullptr;
}

void CUIClient::onAccountCashUpdated(int requestId, int account, double currentBalance,
                                   double availableBalance, double withdrawableBalance)
{
    FMTLOG(fmtlog::INF, "UIClient::onAccountCashUpdated - 请求ID: {}, 账号: {}, 当前余额: {}, 可用余额: {}, 可取余额: {}",
            requestId, account, currentBalance, availableBalance, withdrawableBalance);
    
    qDebug() << "===== 资金数据更新 =====";
    qDebug() << "请求ID:" << requestId;
    qDebug() << "账号:" << account;
    qDebug() << "当前余额:" << currentBalance;
    qDebug() << "可用余额:" << availableBalance;
    qDebug() << "可取余额:" << withdrawableBalance;
    
    // 更新资金数据成员变量
    m_currentBalance = currentBalance;
    m_availableBalance = availableBalance;
    m_withdrawableBalance = withdrawableBalance;
    
    // 发送信号通知界面更新
    emit accountCashUpdated(requestId, account, m_currentBalance, m_availableBalance, m_withdrawableBalance);
}

double CUIClient::getCurrentBalance() const
{
    return m_currentBalance;
}

double CUIClient::getAvailableBalance() const
{
    return m_availableBalance;
}

double CUIClient::getWithdrawableBalance() const
{
    return m_withdrawableBalance;
}

void CUIClient::queryAccountCash()
{
    FMTLOG(fmtlog::INF, "trading.qml 查询资金操作");
    
    qDebug() << "===== 查询资金操作开始 =====";
    
    // 调用查询资金函数
    int result = ReqQryAccountCash();
    
    if (result == 0) {
        QString successMsg = "查询资金请求已发送";
        FMTLOG(fmtlog::INF, "trading.qml 查询资金成功 - {}", successMsg.toStdString());
        qDebug() << successMsg;
        qDebug() << "===== 查询资金操作完成 =====";
        return;
    } else {
        QString errorMsg = QString("查询资金请求发送失败! 错误码: %1").arg(result);
        FMTLOG(fmtlog::ERR, "trading.qml 查询资金失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        qDebug() << "===== 查询资金操作失败 =====";
    }
}

void CUIClient::queryBalance()
{
    FMTLOG(fmtlog::INF, "trading.qml 查询资金信息操作");
    
    qDebug() << "===== 查询资金信息操作开始 =====";
    
    // 调用查询资金信息函数
    int result = ReqQryBalance();
    
    if (result == 0) {
        QString successMsg = "查询资金信息请求已发送";
        FMTLOG(fmtlog::INF, "trading.qml 查询资金信息成功 - {}", successMsg.toStdString());
        qDebug() << successMsg;
        qDebug() << "===== 查询资金信息操作完成 =====";
        return;
    } else {
        QString errorMsg = QString("查询资金信息请求发送失败! 错误码: %1").arg(result);
        FMTLOG(fmtlog::ERR, "trading.qml 查询资金信息失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        qDebug() << "===== 查询资金信息操作失败 =====";
    }
}

void CUIClient::onBalanceUpdated(int account, double initialBalance, double availableBalance,
                               double hKAvailableBalance, double marketValue, double totalAsset,
                               double cashAsset, double withdrawableBalance, double margin,
                               double availableMargin, double usedMarginByCombStrategy,
                               double normalBorrowingCash, double specialBorrowingCash)
{
    FMTLOG(fmtlog::INF, "UIClient::onBalanceUpdated - 账号: {}, 初始余额: {}, 可用余额: {}, 沪深可用余额: {}, 市值: {}, 总资产: {}, 现金资产: {}, 可取余额: {}, 保证金: {}, 可用保证金: {}, 组合策略占用保证金: {}, 普通融资: {}, 专项融资: {}",
            account, initialBalance, availableBalance, hKAvailableBalance, marketValue,
            totalAsset, cashAsset, withdrawableBalance, margin, availableMargin,
            usedMarginByCombStrategy, normalBorrowingCash, specialBorrowingCash);
    
    qDebug() << "===== 资金信息数据更新 =====";
    qDebug() << "账号:" << account;
    qDebug() << "初始余额:" << initialBalance;
    qDebug() << "可用余额:" << availableBalance;
    qDebug() << "沪深可用余额:" << hKAvailableBalance;
    qDebug() << "市值:" << marketValue;
    qDebug() << "总资产:" << totalAsset;
    qDebug() << "现金资产:" << cashAsset;
    qDebug() << "可取余额:" << withdrawableBalance;
    qDebug() << "保证金:" << margin;
    qDebug() << "可用保证金:" << availableMargin;
    qDebug() << "组合策略占用保证金:" << usedMarginByCombStrategy;
    qDebug() << "普通过融资:" << normalBorrowingCash;
    qDebug() << "专项融资:" << specialBorrowingCash;
    
    // 发送信号通知界面更新
    emit balanceUpdated(account, initialBalance, availableBalance, hKAvailableBalance,
                    marketValue, totalAsset, cashAsset, withdrawableBalance,
                    margin, availableMargin, usedMarginByCombStrategy,
                    normalBorrowingCash, specialBorrowingCash);
}

void CUIClient::transferCash(int side, double amount, int transferCashType)
{
    FMTLOG(fmtlog::INF, "trading.qml 双中心资金调拨操作 - 调拨方向: {}, 调拨金额: {}, 调拨类型: {}",
            side, amount, transferCashType);
    
    qDebug() << "===== 双中心资金调拨操作开始 =====";
    qDebug() << "调拨方向:" << side << "(1=划入资金, 2=划出资金)";
    qDebug() << "调拨金额:" << amount;
    qDebug() << "调拨类型:" << transferCashType << "(1=主柜台资金调拨, 2=双中心资金调拨)";
    
    // 检查参数有效性
    if (side < 1 || side > 2) {
        QString errorMsg = "错误: 调拨方向无效 (1=划入资金, 2=划出资金)";
        FMTLOG(fmtlog::ERR, "trading.qml 双中心资金调拨失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        qDebug() << "===== 双中心资金调拨操作失败 =====";
        return;
    }
    
    if (amount <= 0) {
        QString errorMsg = "错误: 调拨金额必须大于0";
        FMTLOG(fmtlog::ERR, "trading.qml 双中心资金调拨失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        qDebug() << "===== 双中心资金调拨操作失败 =====";
        return;
    }
    
    if (transferCashType < 1 || transferCashType > 2) {
        QString errorMsg = "错误: 调拨类型无效 (1=主柜台资金调拨, 2=双中心资金调拨)";
        FMTLOG(fmtlog::ERR, "trading.qml 双中心资金调拨失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        qDebug() << "===== 双中心资金调拨操作失败 =====";
        return;
    }
    
    // 调用双中心资金调拨函数
    int result = ReqTwoMarketTransferCash(static_cast<uint8_t>(side), amount, static_cast<uint8_t>(transferCashType));
    
    if (result == 0) {
        QString successMsg = QString("双中心资金调拨请求已发送! 调拨方向: %1, 调拨金额: %2, 调拨类型: %3")
            .arg(side == 1 ? "划入资金" : "划出资金")
            .arg(amount)
            .arg(transferCashType == 1 ? "主柜台资金调拨" : "双中心资金调拨");
        FMTLOG(fmtlog::INF, "trading.qml 双中心资金调拨成功 - {}", successMsg.toStdString());
        qDebug() << successMsg;
        qDebug() << "===== 双中心资金调拨操作完成 =====";
        return;
    } else {
        QString errorMsg = QString("双中心资金调拨请求发送失败! 错误码: %1").arg(result);
        FMTLOG(fmtlog::ERR, "trading.qml 双中心资金调拨失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        qDebug() << "===== 双中心资金调拨操作失败 =====";
    }
}

QString CUIClient::buyStock(const QString &symbol, double price, int volume)
{
    FMTLOG(fmtlog::INF, "trading.qml 买入操作 - 证券代码: {}, 价格: {}, 数量: {}", 
            symbol.toStdString(), price, volume);
    
    qDebug() << "===== 买入操作开始 =====";
    qDebug() << "证券代码:" << symbol;
    qDebug() << "委托价格:" << price;
    qDebug() << "委托数量:" << volume;
    
    // 检查参数有效性
    if (symbol.isEmpty()) {
        QString errorMsg = "错误: 证券代码不能为空";
        FMTLOG(fmtlog::ERR, "trading.qml 买入失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        return errorMsg;
    }
    
    if (price <= 0) {
        QString errorMsg = "错误: 委托价格必须大于0";
        FMTLOG(fmtlog::ERR, "trading.qml 买入失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        return errorMsg;
    }
    
    if (volume <= 0) {
        QString errorMsg = "错误: 委托数量必须大于0";
        FMTLOG(fmtlog::ERR, "trading.qml 买入失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        return errorMsg;
    }
    
    // 调用买入函数
    kmax::order_id_t orderId = 0;
    std::string symbolStd = symbol.toStdString();
    int result = Buy(symbolStd.c_str(), price, volume, &orderId);
    
    if (result == 0) {
        QString successMsg = QString("买入委托成功! 订单号: %1").arg(orderId);
        FMTLOG(fmtlog::INF, "trading.qml 买入成功 - {}", successMsg.toStdString());
        qDebug() << successMsg;
        qDebug() << "===== 买入操作完成 =====";
        return successMsg;
    } else {
        QString errorMsg = QString("买入委托失败! 错误码: %1").arg(result);
        FMTLOG(fmtlog::ERR, "trading.qml 买入失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        qDebug() << "===== 买入操作失败 =====";
        return errorMsg;
    }
}

void CUIClient::onOrderUpdated(const QString &orderTime, const QString &symbol, const QString &side,
                              double price, int orderQty, int cumQty, int leavesQty,
                              const QString &orderStatus, qint64 clientOrderId, qint64 orderId)
{
    FMTLOG(fmtlog::INF, "UIClient::onOrderUpdated - 时间: {}, 代码: {}, 方向: {}, 价格: {}, 数量: {}, 成交: {}, 剩余: {}, 状态: {}, 客户订单号: {}, 柜台订单号: {}",
            orderTime.toStdString(), symbol.toStdString(), side.toStdString(),
            price, orderQty, cumQty, leavesQty, orderStatus.toStdString(),
            clientOrderId, orderId);
    
    qDebug() << "===== 订单数据更新 =====";
    qDebug() << "委托时间:" << orderTime;
    qDebug() << "证券代码:" << symbol;
    qDebug() << "交易方向:" << side;
    qDebug() << "委托价格:" << price;
    qDebug() << "委托数量:" << orderQty;
    qDebug() << "累计成交:" << cumQty;
    qDebug() << "剩余数量:" << leavesQty;
    qDebug() << "订单状态:" << orderStatus;
    qDebug() << "客户订单号:" << clientOrderId;
    qDebug() << "柜台订单号:" << orderId;
    
    // 发送信号通知界面更新
    emit orderUpdated(orderTime, symbol, side, price, orderQty, cumQty, leavesQty, orderStatus, clientOrderId, orderId);
}

void CUIClient::onTradeUpdated(const QString &tradeTime, const QString &symbol, const QString &side,
                               double lastPx, int lastQty, int cumQty, double tradeAmt)
{
    FMTLOG(fmtlog::INF, "UIClient::onTradeUpdated - 时间: {}, 代码: {}, 方向: {}, 价格: {}, 数量: {}, 累计: {}, 金额: {}",
            tradeTime.toStdString(), symbol.toStdString(), side.toStdString(),
            lastPx, lastQty, cumQty, tradeAmt);
    
    qDebug() << "===== 成交数据更新 =====";
    qDebug() << "成交时间:" << tradeTime;
    qDebug() << "证券代码:" << symbol;
    qDebug() << "交易方向:" << side;
    qDebug() << "成交价格:" << lastPx;
    qDebug() << "成交数量:" << lastQty;
    qDebug() << "累计成交:" << cumQty;
    qDebug() << "成交金额:" << tradeAmt;
    
    // 发送信号通知界面更新
    emit tradeUpdated(tradeTime, symbol, side, lastPx, lastQty, cumQty, tradeAmt);
}

void CUIClient::onPositionUpdated(const QString &symbol, const QString &securityAccount,
                                int availableQty, int lastestQty, int frozenQty,
                                double costPrice, double profitAndLoss, double marketValue)
{
    FMTLOG(fmtlog::INF, "UIClient::onPositionUpdated - 代码: {}, 证券账号: {}, 可用: {}, 最新: {}, 冻结: {}, 成本: {}, 损益: {}, 市值: {}",
            symbol.toStdString(), securityAccount.toStdString(),
            availableQty, lastestQty, frozenQty,
            costPrice, profitAndLoss, marketValue);
    
    qDebug() << "===== 持仓数据更新 =====";
    qDebug() << "证券代码:" << symbol;
    qDebug() << "证券账号:" << securityAccount;
    qDebug() << "可用数量:" << availableQty;
    qDebug() << "最新数量:" << lastestQty;
    qDebug() << "冻结数量:" << frozenQty;
    qDebug() << "成本价:" << costPrice;
    qDebug() << "损益:" << profitAndLoss;
    qDebug() << "市值:" << marketValue;
    
    // 发送信号通知界面更新
    emit positionUpdated(symbol, securityAccount, availableQty, lastestQty, frozenQty, costPrice, profitAndLoss, marketValue);
}

QString CUIClient::sellStock(const QString &symbol, double price, int volume)
{
    FMTLOG(fmtlog::INF, "trading.qml 卖出操作 - 证券代码: {}, 价格: {}, 数量: {}", 
            symbol.toStdString(), price, volume);
    
    qDebug() << "===== 卖出操作开始 =====";
    qDebug() << "证券代码:" << symbol;
    qDebug() << "委托价格:" << price;
    qDebug() << "委托数量:" << volume;
    
    // 检查参数有效性
    if (symbol.isEmpty()) {
        QString errorMsg = "错误: 证券代码不能为空";
        FMTLOG(fmtlog::ERR, "trading.qml 卖出失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        return errorMsg;
    }
    
    if (price <= 0) {
        QString errorMsg = "错误: 委托价格必须大于0";
        FMTLOG(fmtlog::ERR, "trading.qml 卖出失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        return errorMsg;
    }
    
    if (volume <= 0) {
        QString errorMsg = "错误: 委托数量必须大于0";
        FMTLOG(fmtlog::ERR, "trading.qml 卖出失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        return errorMsg;
    }
    
    // 调用卖出函数
    kmax::order_id_t orderId = 0;
    std::string symbolStd = symbol.toStdString();
    int result = Sell(symbolStd.c_str(), price, volume, &orderId);
    
    if (result == 0) {
        QString successMsg = QString("卖出委托成功! 订单号: %1").arg(orderId);
        FMTLOG(fmtlog::INF, "trading.qml 卖出成功 - {}", successMsg.toStdString());
        qDebug() << successMsg;
        qDebug() << "===== 卖出操作完成 =====";
        return successMsg;
    } else {
        QString errorMsg = QString("卖出委托失败! 错误码: %1").arg(result);
        FMTLOG(fmtlog::ERR, "trading.qml 卖出失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        qDebug() << "===== 卖出操作失败 =====";
        return errorMsg;
    }
}

QString CUIClient::cancelOrderById(qint64 clientOrderId, qint64 orderId)
{
    FMTLOG(fmtlog::INF, "trading.qml 撤单操作 - 客户订单号: {}, 订单号: {}", 
            clientOrderId, orderId);
    
    qDebug() << "===== 撤单操作开始 =====";
    qDebug() << "客户订单号:" << clientOrderId;
    qDebug() << "订单号:" << orderId;
    
    // 检查参数有效性
    if (clientOrderId == 0 && orderId == 0) {
        QString errorMsg = "错误: 客户订单号和订单号不能同时为0";
        FMTLOG(fmtlog::ERR, "trading.qml 撤单失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        return errorMsg;
    }
    
    // 调用撤单函数
    int result = DeleteOrder(clientOrderId, orderId);
    
    if (result == 0) {
        QString successMsg = QString("撤单委托成功! 客户订单号: %1, 订单号: %2")
                             .arg(clientOrderId).arg(orderId);
        FMTLOG(fmtlog::INF, "trading.qml 撤单成功 - {}", successMsg.toStdString());
        qDebug() << successMsg;
        qDebug() << "===== 撤单操作完成 =====";
        return successMsg;
    } else {
        QString errorMsg = QString("撤单委托失败! 错误码: %1").arg(result);
        FMTLOG(fmtlog::ERR, "trading.qml 撤单失败 - {}", errorMsg.toStdString());
        qWarning() << errorMsg;
        qDebug() << "===== 撤单操作失败 =====";
        return errorMsg;
    }
}
