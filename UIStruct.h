#ifndef UISTRUCT_H
#define UISTRUCT_H

#include <QString>

// 股票数据类
class UICThostFtdcTSRunInfoField {
public:
    // 默认构造函数
    UICThostFtdcTSRunInfoField();
    
    UICThostFtdcTSRunInfoField(const QString &code, const QString &name, const QString &status,
          double change, int orderQty, int tradeQty, int cancelQty, double buyPrice);
    
    QString code() const;
    QString name() const;
    QString status() const;
    double change() const;
    int orderQty() const;
    int tradeQty() const;
    int cancelQty() const;
    double buyPrice() const;
    bool checked() const;
    
    void setChecked(bool checked);
    void setName(const QString &name);
    void setStatus(const QString &status);
    void setChange(double change);
    
private:
    QString m_code;
    QString m_name;
    QString m_status;
    double m_change;
    int m_orderQty;
    int m_tradeQty;
    int m_cancelQty;
    double m_buyPrice;
    bool m_checked;
};

#endif // UISTRUCT_H