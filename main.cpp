#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QWindow>
#include <QFile>
#include <QProcess>
#include <QCoreApplication>
#include <QDir>
#include <QDebug>
#include <QQmlError>
#include <QScreen>
#include "UIModelTSRunInfo.h"
#include "configmodel.h"
#include "UIClient.h"




int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    
    QGuiApplication app(argc, argv);
    
    // 创建QML引擎
    QQmlApplicationEngine engine;
    
    // 创建UICThostFtdcTSRunInfoFieldTableModel并注册到QML
    UICThostFtdcTSRunInfoFieldTableModel stockModel;
    engine.rootContext()->setContextProperty("stockModel", &stockModel);
    
    // 注册ConfigModel类型到QML
    qmlRegisterType<ConfigModel>("ConfigModel", 1, 0, "ConfigModel");
    
    // 创建ConfigModel实例并注册到QML
    ConfigModel configModel;
    engine.rootContext()->setContextProperty("configModel", &configModel);
    
    // 创建CUIClient并注册到QML
    CUIClient uiClient;
    engine.rootContext()->setContextProperty("uiClient", &uiClient);
    
    // 连接信号和槽
    bool connectSuccess = QObject::connect(&uiClient, &CUIClient::runInfoDataReady, &stockModel, &UICThostFtdcTSRunInfoFieldTableModel::updateStocks);
    qDebug() << "信号和槽连接成功: " << connectSuccess;
    
    // 连接单个运行信息更新信号和槽
    bool connectSingleSuccess = QObject::connect(&uiClient, &CUIClient::updateStock, &stockModel, &UICThostFtdcTSRunInfoFieldTableModel::updateStock);
    qDebug() << "单个信号和槽连接成功: " << connectSingleSuccess;
    
    // 连接删除股票信号和槽
    bool connectDeleteSuccess = QObject::connect(&uiClient, &CUIClient::deleteStock, &stockModel, &UICThostFtdcTSRunInfoFieldTableModel::deleteStock);
    qDebug() << "删除信号和槽连接成功: " << connectDeleteSuccess;
    
    // 连接行情数据更新信号和槽
    bool connectMarketDataSuccess = QObject::connect(&uiClient, &CUIClient::marketDataUpdated, &uiClient, &CUIClient::onMarketDataUpdated);
    qDebug() << "行情数据更新信号和槽连接成功: " << connectMarketDataSuccess;
    

    
    // 获取应用程序当前目录并暴露给QML
    QString appDir = QCoreApplication::applicationDirPath();
    engine.rootContext()->setContextProperty("appDir", appDir);
    
    // 创建data目录
    QDir dataDir(appDir + "/data");
    if (!dataDir.exists()) {
        if (!dataDir.mkpath(".")) {
            qWarning() << "无法创建data目录";
        }
    }
    
    // 测试日志输出
    qDebug() << "测试日志输出: 程序运行正常";
    
    // 使用资源路径加载主监控界面QML文件
    const QUrl mainUrl(QStringLiteral("qrc:/main.qml"));
    
    // 简化的objectCreated信号连接
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [](QObject *obj, const QUrl &objUrl) {
        if (obj) {
            QWindow *window = qobject_cast<QWindow*>(obj);
            if (window) {
                qDebug() << "窗口已创建，显示窗口:" << objUrl;
                window->show();
                window->raise();
                window->requestActivate();
            } else {
                qDebug() << "创建的对象不是窗口:" << obj->metaObject()->className();
            }
        } else {
            qDebug() << "无法创建对象:" << objUrl;
        }
    });
    
    // 加载主窗口QML
    engine.load(mainUrl);
    
    // 直接检查并显示主窗口
    if (!engine.rootObjects().isEmpty()) {
        QObject *rootObj = engine.rootObjects().first();
        QWindow *rootWindow = qobject_cast<QWindow*>(rootObj);
        if (rootWindow) {
            qDebug() << "直接显示主窗口";
            // 调整窗口位置到屏幕中央
            QScreen *screen = QGuiApplication::primaryScreen();
            QRect screenGeometry = screen->geometry();
            int x = (screenGeometry.width() - 1200) / 2;
            int y = (screenGeometry.height() - 800) / 2;
            
            rootWindow->setGeometry(x, y, 1200, 800);
            rootWindow->show();
            rootWindow->raise();
            rootWindow->requestActivate();
            qDebug() << "主窗口位置:" << rootWindow->geometry();
            qDebug() << "主窗口可见性:" << rootWindow->isVisible();
            qDebug() << "主窗口状态:" << rootWindow->visibility();
        } else {
            qDebug() << "根对象不是窗口，类型:" << rootObj->metaObject()->className();
        }
    } else {
        qDebug() << "根对象列表为空";
    }
    
    // 创建第二个引擎实例，用于加载交易界面
    QQmlApplicationEngine tradingEngine;
    
    // 为第二个引擎注册相同的上下文属性
    tradingEngine.rootContext()->setContextProperty("stockModel", &stockModel);
    tradingEngine.rootContext()->setContextProperty("configModel", &configModel);
    tradingEngine.rootContext()->setContextProperty("uiClient", &uiClient);
    tradingEngine.rootContext()->setContextProperty("appDir", appDir);
    
    // 注册ConfigModel类型到第二个引擎
    qmlRegisterType<ConfigModel>("ConfigModel", 1, 0, "ConfigModel");
    
    // 使用资源路径加载交易界面QML文件
    const QUrl tradingUrl(QStringLiteral("qrc:/trading.qml"));
    QObject::connect(&tradingEngine, &QQmlApplicationEngine::objectCreated,
                     &app, [tradingUrl](QObject *obj, const QUrl &objUrl) {
        if (obj && tradingUrl == objUrl) {
            QWindow *tradingWindow = qobject_cast<QWindow*>(obj);
            if (tradingWindow) {
                qDebug() << "交易窗口已创建，显示窗口";
                tradingWindow->show();
                tradingWindow->raise();
                tradingWindow->requestActivate();
                tradingWindow->setGeometry(1350, 100, 1000, 800); // 设置位置和大小
            } else {
                qDebug() << "交易窗口创建失败，根对象不是QWindow类型";
            }
        } else if (!obj && tradingUrl == objUrl) {
            qDebug() << "交易窗口创建失败，obj为null";
        }
    }, Qt::QueuedConnection);
    tradingEngine.load(tradingUrl);

    // 创建第三个引擎实例，用于加载风控界面
    QQmlApplicationEngine riskEngine;
    
    // 为第三个引擎注册相同的上下文属性
    riskEngine.rootContext()->setContextProperty("stockModel", &stockModel);
    riskEngine.rootContext()->setContextProperty("configModel", &configModel);
    riskEngine.rootContext()->setContextProperty("uiClient", &uiClient);
    riskEngine.rootContext()->setContextProperty("appDir", appDir);
    
    // 注册ConfigModel类型到第三个引擎
    qmlRegisterType<ConfigModel>("ConfigModel", 1, 0, "ConfigModel");
    
    // 使用资源路径加载风控界面QML文件
    const QUrl riskUrl(QStringLiteral("qrc:/risk.qml"));
    QObject::connect(&riskEngine, &QQmlApplicationEngine::objectCreated,
                     &app, [riskUrl](QObject *obj, const QUrl &objUrl) {
        if (obj && riskUrl == objUrl) {
            QWindow *riskWindow = qobject_cast<QWindow*>(obj);
            if (riskWindow) {
                qDebug() << "风控窗口已创建，显示窗口";
                riskWindow->show();
                riskWindow->raise();
                riskWindow->requestActivate();
                riskWindow->setGeometry(100, 100, 1000, 800); // 设置位置和大小
            } else {
                qDebug() << "风控窗口创建失败，根对象不是QWindow类型";
            }
        } else if (!obj && riskUrl == objUrl) {
            qDebug() << "风控窗口创建失败，obj为null";
        }
    }, Qt::QueuedConnection);
    riskEngine.load(riskUrl);

     // 在信号和槽连接之后手动调用init()函数
    uiClient.init();
    
    int result = app.exec();
    
    return result;
}
