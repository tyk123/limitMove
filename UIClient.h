#pragma once
#include <QObject>
#include <QDir>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QList>
#include <QMap>
#include <QStringList>
#include <QSettings>
#include <QThread>
#include <QCoreApplication>
#include "configmodel.h"
#include "UIStruct.h"

// 查询资金函数声明
extern int ReqQryAccountCash();

// 查询资金信息函数声明
extern int ReqQryBalance();

// 双中心资金调拨函数声明
extern int ReqTwoMarketTransferCash(const uint8_t side, const double amount, const uint8_t transferCashType);

class CUIClient : public QObject
{
    Q_OBJECT
public:
    explicit CUIClient(QObject *parent = nullptr);
    ~CUIClient();

    // 可以在这里添加公共方法声明
    
    // 行情数据更新回调函数
    static void onMarketDataUpdatedCallback(const char *code, double change);
    
    // 获取单例实例
    static CUIClient *instance();
    
private:
    // 单例实例
    static CUIClient *s_instance;

signals:
    // 发送运行信息数据信号
    void runInfoDataReady(const QMap<QString, UICThostFtdcTSRunInfoField> &runInfoMap);
    // 发送单个运行信息更新信号
    void updateStock(const UICThostFtdcTSRunInfoField runInfo);
    // 发送删除股票信号
    void deleteStock(const QString &stockCode);

    // 订单数据更新信号
    void orderUpdated(const QString &orderTime, const QString &symbol, const QString &side,
                   double price, int orderQty, int cumQty, int leavesQty,
                   const QString &orderStatus, qint64 clientOrderId, qint64 orderId);

    // 成交数据更新信号
    void tradeUpdated(const QString &tradeTime, const QString &symbol, const QString &side,
                    double lastPx, int lastQty, int cumQty, double tradeAmt);

    // 持仓数据更新信号
    void positionUpdated(const QString &symbol, const QString &securityAccount,
                      int availableQty, int lastestQty, int frozenQty,
                      double costPrice, double profitAndLoss, double marketValue);

    // 资金信息数据更新信号
    void balanceUpdated(int account, double initialBalance, double availableBalance,
                    double hKAvailableBalance, double marketValue, double totalAsset,
                    double cashAsset, double withdrawableBalance, double margin,
                    double availableMargin, double usedMarginByCombStrategy,
                    double normalBorrowingCash, double specialBorrowingCash);

    signals:
    // 接收行情数据更新的信号
    void marketDataUpdated(const QString &code, double change);
    
    // 发送资金数据更新信号
    void accountCashUpdated(int requestId, int account, double currentBalance, double availableBalance, double withdrawableBalance);

public slots:
    // 打开本地文件夹目录
    void openLocalDirectory(const QString &path);
    
    // 根据股票代码获取股票名称
    Q_INVOKABLE QString getStockNameByCode(const QString &stockCode);
    
    // 启动策略
    void startStrategy(const QStringList &stockCodes);
    
    // 停止策略
    void stopStrategy(const QStringList &stockCodes);
    
    // 撤单
    void cancelOrder(const QStringList &stockCodes);
    
    // 删除策略
    void deleteStrategy(const QStringList &stockCodes);
    
    // 初始化函数
    void init();
    
    // 保存并应用策略
    void saveAndApplyStrategy(ConfigModel *configModel);
    
    // 获取配置信息
    Q_INVOKABLE ConfigModel* getConfigByCode(const QString &stockCode);
    
    // 接收行情数据更新
    void onMarketDataUpdated(const QString &code, double change);
    
    // 获取当前资金余额
    Q_INVOKABLE double getCurrentBalance() const;
    
    // 获取可用资金余额
    Q_INVOKABLE double getAvailableBalance() const;
    
    // 获取可取资金余额
    Q_INVOKABLE double getWithdrawableBalance() const;
    
    // 查询资金
    Q_INVOKABLE void queryAccountCash();
    
    // 查询资金信息
    Q_INVOKABLE void queryBalance();
    
    // 双中心资金调拨
    Q_INVOKABLE void transferCash(int side, double amount, int transferCashType);

    // 买入股票
    Q_INVOKABLE QString buyStock(const QString &symbol, double price, int volume);

    // 卖出股票
    Q_INVOKABLE QString sellStock(const QString &symbol, double price, int volume);

    // 撤单
    Q_INVOKABLE QString cancelOrderById(qint64 clientOrderId, qint64 orderId);

    // 处理订单数据更新（从 CTSManager 调用）
    void onOrderUpdated(const QString &orderTime, const QString &symbol, const QString &side,
                      double price, int orderQty, int cumQty, int leavesQty,
                      const QString &orderStatus, qint64 clientOrderId, qint64 orderId);

    // 处理成交数据更新（从 CTSManager 调用）
    void onTradeUpdated(const QString &tradeTime, const QString &symbol, const QString &side,
                       double lastPx, int lastQty, int cumQty, double tradeAmt);

    // 处理持仓数据更新（从 CTSManager 调用）
    void onPositionUpdated(const QString &symbol, const QString &securityAccount,
                        int availableQty, int lastestQty, int frozenQty,
                        double costPrice, double profitAndLoss, double marketValue);

    // 处理资金数据更新（从 CTSManager 调用）
    void onAccountCashUpdated(int requestId, int account, double currentBalance,
                           double availableBalance, double withdrawableBalance);

    // 处理资金信息数据更新（从 CTSManager 调用）
    void onBalanceUpdated(int account, double initialBalance, double availableBalance,
                       double hKAvailableBalance, double marketValue, double totalAsset,
                       double cashAsset, double withdrawableBalance, double margin,
                       double availableMargin, double usedMarginByCombStrategy,
                       double normalBorrowingCash, double specialBorrowingCash);

private:
    // 保存配置模型的映射，key为股票代码
    QMap<QString, ConfigModel*> m_configMap;

    QMap<QString, UICThostFtdcTSRunInfoField> m_runinfoMap;
   private slots:
    // 从配置文件加载配置
    ConfigModel* loadConfigFromFile(const QString &filePath);
    
private:
    // 资金数据
    double m_currentBalance;
    double m_availableBalance;
    double m_withdrawableBalance;
};
