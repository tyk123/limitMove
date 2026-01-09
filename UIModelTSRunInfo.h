#ifndef UICTHOSTFTDCTSRUNINFOFIELDTABLEMODEL_H
#define UICTHOSTFTDCTSRUNINFOFIELDTABLEMODEL_H

#include <QAbstractListModel>
#include <QVector>
#include "UIStruct.h"

// 股票数据模型类
class UICThostFtdcTSRunInfoFieldTableModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum StockRole {
        CheckedRole = Qt::UserRole + 1,
        CodeRole,
        NameRole,
        StatusRole,
        ChangeRole,
        OrderQtyRole,
        TradeQtyRole,
        CancelQtyRole,
        BuyPriceRole
    };
    
    explicit UICThostFtdcTSRunInfoFieldTableModel(QObject *parent = nullptr);
    
    // QAbstractItemModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    QHash<int, QByteArray> roleNames() const override;
    
    Q_INVOKABLE int count() const;
    Q_INVOKABLE bool setProperty(int index, const QString &roleName, const QVariant &value);
    Q_INVOKABLE QVariant getProperty(int index, const QString &roleName) const;
    Q_INVOKABLE void selectAll(bool checked);
    Q_INVOKABLE void selectInverse();
    Q_INVOKABLE void addStock(const QString &code, const QString &name, const QString &status,
                              double change, int orderQty, int tradeQty, int cancelQty, double buyPrice);
    Q_INVOKABLE void deleteStock(const QString &code);
    Q_INVOKABLE QStringList getSelectedStockCodes() const;
    
public slots:
    // 接收运行信息数据的槽函数
    void updateStocks(const QMap<QString, UICThostFtdcTSRunInfoField> &runInfoMap);
    // 接收单个运行信息更新的槽函数
    void updateStock(const UICThostFtdcTSRunInfoField runInfo);
private:
    QList<UICThostFtdcTSRunInfoField> m_stocks;
};

#endif // UICTHOSTFTDCTSRUNINFOFIELDTABLEMODEL_H