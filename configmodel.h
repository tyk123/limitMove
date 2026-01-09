#ifndef CONFIGMODEL_H
#define CONFIGMODEL_H

#include <QAbstractListModel>
#include <QMap>
#include <QString>

class ConfigModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString stockCode READ stockCode WRITE setStockCode NOTIFY stockCodeChanged)
    Q_PROPERTY(QString stockName READ stockName WRITE setStockName NOTIFY stockNameChanged)
    Q_PROPERTY(QString maxAmount READ maxAmount WRITE setMaxAmount NOTIFY maxAmountChanged)
    Q_PROPERTY(QString maxTimes READ maxTimes WRITE setMaxTimes NOTIFY maxTimesChanged)
    Q_PROPERTY(bool copyStrategy READ copyStrategy WRITE setCopyStrategy NOTIFY copyStrategyChanged)
    Q_PROPERTY(bool boardStrategy READ boardStrategy WRITE setBoardStrategy NOTIFY boardStrategyChanged)
    Q_PROPERTY(QString boardAmount READ boardAmount WRITE setBoardAmount NOTIFY boardAmountChanged)
    Q_PROPERTY(bool sweepStrategy READ sweepStrategy WRITE setSweepStrategy NOTIFY sweepStrategyChanged)
    Q_PROPERTY(QString sweepAmount READ sweepAmount WRITE setSweepAmount NOTIFY sweepAmountChanged)
    Q_PROPERTY(bool cancelStrategy READ cancelStrategy WRITE setCancelStrategy NOTIFY cancelStrategyChanged)
    Q_PROPERTY(QString cancelAmount READ cancelAmount WRITE setCancelAmount NOTIFY cancelAmountChanged)
    Q_PROPERTY(QString delayTime READ delayTime WRITE setDelayTime NOTIFY delayTimeChanged)
    Q_PROPERTY(bool condition1 READ condition1 WRITE setCondition1 NOTIFY condition1Changed)
    Q_PROPERTY(QString condition1Time READ condition1Time WRITE setCondition1Time NOTIFY condition1TimeChanged)
    Q_PROPERTY(QString condition1Percent READ condition1Percent WRITE setCondition1Percent NOTIFY condition1PercentChanged)
    Q_PROPERTY(bool condition2 READ condition2 WRITE setCondition2 NOTIFY condition2Changed)
    Q_PROPERTY(QString condition2Amount READ condition2Amount WRITE setCondition2Amount NOTIFY condition2AmountChanged)
    Q_PROPERTY(bool condition3 READ condition3 WRITE setCondition3 NOTIFY condition3Changed)

public:
    explicit ConfigModel(QObject *parent = nullptr);
    
    QString stockCode() const;
    void setStockCode(const QString &stockCode);
    
    QString stockName() const;
    void setStockName(const QString &stockName);
    
    QString maxAmount() const;
    void setMaxAmount(const QString &maxAmount);
    
    QString maxTimes() const;
    void setMaxTimes(const QString &maxTimes);
    
    bool copyStrategy() const;
    void setCopyStrategy(bool copyStrategy);
    
    bool boardStrategy() const;
    void setBoardStrategy(bool boardStrategy);
    
    QString boardAmount() const;
    void setBoardAmount(const QString &boardAmount);
    
    bool sweepStrategy() const;
    void setSweepStrategy(bool sweepStrategy);
    
    QString sweepAmount() const;
    void setSweepAmount(const QString &sweepAmount);
    
    bool cancelStrategy() const;
    void setCancelStrategy(bool cancelStrategy);
    
    QString cancelAmount() const;
    void setCancelAmount(const QString &cancelAmount);
    
    QString delayTime() const;
    void setDelayTime(const QString &delayTime);
    
    bool condition1() const;
    void setCondition1(bool condition1);
    
    QString condition1Time() const;
    void setCondition1Time(const QString &condition1Time);
    
    QString condition1Percent() const;
    void setCondition1Percent(const QString &condition1Percent);
    
    bool condition2() const;
    void setCondition2(bool condition2);
    
    QString condition2Amount() const;
    void setCondition2Amount(const QString &condition2Amount);
    
    bool condition3() const;
    void setCondition3(bool condition3);
    
signals:
    void stockCodeChanged();
    void stockNameChanged();
    void maxAmountChanged();
    void maxTimesChanged();
    void copyStrategyChanged();
    void boardStrategyChanged();
    void boardAmountChanged();
    void sweepStrategyChanged();
    void sweepAmountChanged();
    void cancelStrategyChanged();
    void cancelAmountChanged();
    void delayTimeChanged();
    void condition1Changed();
    void condition1TimeChanged();
    void condition1PercentChanged();
    void condition2Changed();
    void condition2AmountChanged();
    void condition3Changed();
    
private:
    QString m_stockCode;
    QString m_stockName;
    QString m_maxAmount;
    QString m_maxTimes;
    bool m_copyStrategy;
    bool m_boardStrategy;
    QString m_boardAmount;
    bool m_sweepStrategy;
    QString m_sweepAmount;
    bool m_cancelStrategy;
    QString m_cancelAmount;
    QString m_delayTime;
    bool m_condition1;
    QString m_condition1Time;
    QString m_condition1Percent;
    bool m_condition2;
    QString m_condition2Amount;
    bool m_condition3;
};

#endif // CONFIGMODEL_H
