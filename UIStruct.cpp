#include "UIStruct.h"

// UICThostFtdcTSRunInfoField类实现
// 默认构造函数
UICThostFtdcTSRunInfoField::UICThostFtdcTSRunInfoField()
    : m_code(""), m_name(""), m_status(""), m_change(0.0),
      m_orderQty(0), m_tradeQty(0), m_cancelQty(0),
      m_buyPrice(0.0), m_checked(false)
{}

UICThostFtdcTSRunInfoField::UICThostFtdcTSRunInfoField(const QString &code, const QString &name, const QString &status,
             double change, int orderQty, int tradeQty, int cancelQty, double buyPrice)
    : m_code(code), m_name(name), m_status(status), m_change(change),
      m_orderQty(orderQty), m_tradeQty(tradeQty), m_cancelQty(cancelQty),
      m_buyPrice(buyPrice), m_checked(false)
{}

QString UICThostFtdcTSRunInfoField::code() const {
    return m_code;
}

QString UICThostFtdcTSRunInfoField::name() const {
    return m_name;
}

QString UICThostFtdcTSRunInfoField::status() const {
    return m_status;
}

double UICThostFtdcTSRunInfoField::change() const {
    return m_change;
}

int UICThostFtdcTSRunInfoField::orderQty() const {
    return m_orderQty;
}

int UICThostFtdcTSRunInfoField::tradeQty() const {
    return m_tradeQty;
}

int UICThostFtdcTSRunInfoField::cancelQty() const {
    return m_cancelQty;
}

double UICThostFtdcTSRunInfoField::buyPrice() const {
    return m_buyPrice;
}

bool UICThostFtdcTSRunInfoField::checked() const {
    return m_checked;
}

void UICThostFtdcTSRunInfoField::setChecked(bool checked) {
    m_checked = checked;
}

void UICThostFtdcTSRunInfoField::setName(const QString &name) {
    m_name = name;
}

void UICThostFtdcTSRunInfoField::setStatus(const QString &status) {
    m_status = status;
}

void UICThostFtdcTSRunInfoField::setChange(double change) {
    m_change = change;
}