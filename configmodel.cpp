#include "configmodel.h"
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QDateTime>

ConfigModel::ConfigModel(QObject *parent)
    : QObject(parent)
    , m_stockCode("SH600234")
    , m_stockName("科新发展")
    , m_maxAmount("100")
    , m_maxTimes("20")
    , m_copyStrategy(false)
    , m_boardStrategy(false)
    , m_boardAmount("1000")
    , m_sweepStrategy(false)
    , m_sweepAmount("500")
    , m_cancelStrategy(false)
    , m_cancelAmount("300")
    , m_delayTime("200")
    , m_condition1(false)
    , m_condition1Time("5000")
    , m_condition1Percent("25")
    , m_condition2(false)
    , m_condition2Amount("500")
    , m_condition3(false)
{}



QString ConfigModel::stockCode() const
{
    return m_stockCode;
}

void ConfigModel::setStockCode(const QString &stockCode)
{
    if (m_stockCode != stockCode) {
        m_stockCode = stockCode;
        emit stockCodeChanged();
    }
}

QString ConfigModel::stockName() const
{
    return m_stockName;
}

void ConfigModel::setStockName(const QString &stockName)
{
    if (m_stockName != stockName) {
        m_stockName = stockName;
        emit stockNameChanged();
    }
}

QString ConfigModel::maxAmount() const
{
    return m_maxAmount;
}

void ConfigModel::setMaxAmount(const QString &maxAmount)
{
    if (m_maxAmount != maxAmount) {
        m_maxAmount = maxAmount;
        emit maxAmountChanged();
    }
}

QString ConfigModel::maxTimes() const
{
    return m_maxTimes;
}

void ConfigModel::setMaxTimes(const QString &maxTimes)
{
    if (m_maxTimes != maxTimes) {
        m_maxTimes = maxTimes;
        emit maxTimesChanged();
    }
}

bool ConfigModel::copyStrategy() const
{
    return m_copyStrategy;
}

void ConfigModel::setCopyStrategy(bool copyStrategy)
{
    if (m_copyStrategy != copyStrategy) {
        m_copyStrategy = copyStrategy;
        emit copyStrategyChanged();
    }
}

bool ConfigModel::boardStrategy() const
{
    return m_boardStrategy;
}

void ConfigModel::setBoardStrategy(bool boardStrategy)
{
    if (m_boardStrategy != boardStrategy) {
        m_boardStrategy = boardStrategy;
        emit boardStrategyChanged();
    }
}

QString ConfigModel::boardAmount() const
{
    return m_boardAmount;
}

void ConfigModel::setBoardAmount(const QString &boardAmount)
{
    if (m_boardAmount != boardAmount) {
        m_boardAmount = boardAmount;
        emit boardAmountChanged();
    }
}

bool ConfigModel::sweepStrategy() const
{
    return m_sweepStrategy;
}

void ConfigModel::setSweepStrategy(bool sweepStrategy)
{
    if (m_sweepStrategy != sweepStrategy) {
        m_sweepStrategy = sweepStrategy;
        emit sweepStrategyChanged();
    }
}

QString ConfigModel::sweepAmount() const
{
    return m_sweepAmount;
}

void ConfigModel::setSweepAmount(const QString &sweepAmount)
{
    if (m_sweepAmount != sweepAmount) {
        m_sweepAmount = sweepAmount;
        emit sweepAmountChanged();
    }
}

bool ConfigModel::cancelStrategy() const
{
    return m_cancelStrategy;
}

void ConfigModel::setCancelStrategy(bool cancelStrategy)
{
    if (m_cancelStrategy != cancelStrategy) {
        m_cancelStrategy = cancelStrategy;
        emit cancelStrategyChanged();
    }
}

QString ConfigModel::cancelAmount() const
{
    return m_cancelAmount;
}

void ConfigModel::setCancelAmount(const QString &cancelAmount)
{
    if (m_cancelAmount != cancelAmount) {
        m_cancelAmount = cancelAmount;
        emit cancelAmountChanged();
    }
}

QString ConfigModel::delayTime() const
{
    return m_delayTime;
}

void ConfigModel::setDelayTime(const QString &delayTime)
{
    if (m_delayTime != delayTime) {
        m_delayTime = delayTime;
        emit delayTimeChanged();
    }
}

bool ConfigModel::condition1() const
{
    return m_condition1;
}

void ConfigModel::setCondition1(bool condition1)
{
    if (m_condition1 != condition1) {
        m_condition1 = condition1;
        emit condition1Changed();
    }
}

QString ConfigModel::condition1Time() const
{
    return m_condition1Time;
}

void ConfigModel::setCondition1Time(const QString &condition1Time)
{
    if (m_condition1Time != condition1Time) {
        m_condition1Time = condition1Time;
        emit condition1TimeChanged();
    }
}

QString ConfigModel::condition1Percent() const
{
    return m_condition1Percent;
}

void ConfigModel::setCondition1Percent(const QString &condition1Percent)
{
    if (m_condition1Percent != condition1Percent) {
        m_condition1Percent = condition1Percent;
        emit condition1PercentChanged();
    }
}

bool ConfigModel::condition2() const
{
    return m_condition2;
}

void ConfigModel::setCondition2(bool condition2)
{
    if (m_condition2 != condition2) {
        m_condition2 = condition2;
        emit condition2Changed();
    }
}

QString ConfigModel::condition2Amount() const
{
    return m_condition2Amount;
}

void ConfigModel::setCondition2Amount(const QString &condition2Amount)
{
    if (m_condition2Amount != condition2Amount) {
        m_condition2Amount = condition2Amount;
        emit condition2AmountChanged();
    }
}

bool ConfigModel::condition3() const
{
    return m_condition3;
}

void ConfigModel::setCondition3(bool condition3)
{
    if (m_condition3 != condition3) {
        m_condition3 = condition3;
        emit condition3Changed();
    }
}
