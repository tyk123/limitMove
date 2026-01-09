#include "UIModelTSRunInfo.h"
#include <QFile>
#include <QDir>
#include <QTextStream>
#include <QCoreApplication>
#include <QRegularExpression>

// UICThostFtdcTSRunInfoFieldTableModel类实现
UICThostFtdcTSRunInfoFieldTableModel::UICThostFtdcTSRunInfoFieldTableModel(QObject *parent) : QAbstractListModel(parent)
{
    // 初始化50条模拟数据
    for (int i = 1; i <= 50; ++i) {
        QString code = QString("SH%1").arg(600000 + i, 6, 10, QChar('0'));
        QString name = QString("股票%1").arg(i);
        QString status = i % 5 == 0 ? "暂停中" : "运行中";
        double change = (i % 10) + (i % 3) * 0.1;
        int orderQty = (i % 5) * 100;
        int tradeQty = (i % 5) * 50;
        int cancelQty = (i % 5) * 20;
        double buyPrice = 100 + (i % 20) + (i % 7) * 0.1;
        
        m_stocks.append(UICThostFtdcTSRunInfoField(code, name, status, change, orderQty, tradeQty, cancelQty, buyPrice));
    }
}

int UICThostFtdcTSRunInfoFieldTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_stocks.count();
}

QVariant UICThostFtdcTSRunInfoFieldTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();
    
    const UICThostFtdcTSRunInfoField &stock = m_stocks[index.row()];
    
    switch (role) {
    case UICThostFtdcTSRunInfoFieldTableModel::CheckedRole:
        return stock.checked();
    case UICThostFtdcTSRunInfoFieldTableModel::CodeRole:
        return stock.code();
    case UICThostFtdcTSRunInfoFieldTableModel::NameRole:
        return stock.name();
    case UICThostFtdcTSRunInfoFieldTableModel::StatusRole:
        return stock.status();
    case UICThostFtdcTSRunInfoFieldTableModel::ChangeRole:
        return stock.change();
    case UICThostFtdcTSRunInfoFieldTableModel::OrderQtyRole:
        return stock.orderQty();
    case UICThostFtdcTSRunInfoFieldTableModel::TradeQtyRole:
        return stock.tradeQty();
    case UICThostFtdcTSRunInfoFieldTableModel::CancelQtyRole:
        return stock.cancelQty();
    case UICThostFtdcTSRunInfoFieldTableModel::BuyPriceRole:
        return stock.buyPrice();
    default:
        return QVariant();
    }
}

bool UICThostFtdcTSRunInfoFieldTableModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid())
        return false;
    
    UICThostFtdcTSRunInfoField &stock = m_stocks[index.row()];
    
    bool changed = false;
    
    switch (role) {
    case CheckedRole:
        if (stock.checked() != value.toBool()) {
            stock.setChecked(value.toBool());
            changed = true;
        }
        break;
    // 其他角色的setData可以根据需要添加
    default:
        break;
    }
    
    if (changed) {
        emit dataChanged(index, index, {role});
        return true;
    }
    
    return false;
}

Qt::ItemFlags UICThostFtdcTSRunInfoFieldTableModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;
    
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
}

QHash<int, QByteArray> UICThostFtdcTSRunInfoFieldTableModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[CheckedRole] = "checked";
    roles[CodeRole] = "code";
    roles[NameRole] = "name";
    roles[StatusRole] = "status";
    roles[ChangeRole] = "change";
    roles[OrderQtyRole] = "orderQty";
    roles[TradeQtyRole] = "tradeQty";
    roles[CancelQtyRole] = "cancelQty";
    roles[BuyPriceRole] = "buyPrice";
    return roles;
}

int UICThostFtdcTSRunInfoFieldTableModel::count() const
{
    return m_stocks.count();
}

bool UICThostFtdcTSRunInfoFieldTableModel::setProperty(int index, const QString &roleName, const QVariant &value)
{
    if (index < 0 || index >= m_stocks.count())
        return false;
    
    QHash<int, QByteArray> roles = roleNames();
    for (auto it = roles.begin(); it != roles.end(); ++it) {
        if (it.value() == roleName) {
            QModelIndex modelIndex = createIndex(index, 0);
            return setData(modelIndex, value, it.key());
        }
    }
    
    return false;
}

QVariant UICThostFtdcTSRunInfoFieldTableModel::getProperty(int index, const QString &roleName) const
{
    if (index < 0 || index >= m_stocks.count())
        return QVariant();
    
    QHash<int, QByteArray> roles = roleNames();
    for (auto it = roles.begin(); it != roles.end(); ++it) {
        if (it.value() == roleName) {
            QModelIndex modelIndex = createIndex(index, 0);
            return data(modelIndex, it.key());
        }
    }
    
    return QVariant();
}

void UICThostFtdcTSRunInfoFieldTableModel::selectAll(bool checked)
{
    for (int i = 0; i < m_stocks.count(); ++i) {
        UICThostFtdcTSRunInfoField &stock = m_stocks[i];
        if (stock.checked() != checked) {
            stock.setChecked(checked);
            emit dataChanged(createIndex(i, 0), createIndex(i, 0), {CheckedRole});
        }
    }
}

void UICThostFtdcTSRunInfoFieldTableModel::selectInverse()
{
    for (int i = 0; i < m_stocks.count(); ++i) {
        UICThostFtdcTSRunInfoField &stock = m_stocks[i];
        bool newChecked = !stock.checked();
        stock.setChecked(newChecked);
        emit dataChanged(createIndex(i, 0), createIndex(i, 0), {CheckedRole});
    }
}

void UICThostFtdcTSRunInfoFieldTableModel::addStock(const QString &code, const QString &name, const QString &status,
                          double change, int orderQty, int tradeQty, int cancelQty, double buyPrice)
{
    beginInsertRows(QModelIndex(), m_stocks.count(), m_stocks.count());
    m_stocks.append(UICThostFtdcTSRunInfoField(code, name, status, change, orderQty, tradeQty, cancelQty, buyPrice));
    endInsertRows();
}

QStringList UICThostFtdcTSRunInfoFieldTableModel::getSelectedStockCodes() const
{
    QStringList selectedCodes;
    for (const UICThostFtdcTSRunInfoField &stock : m_stocks) {
        if (stock.checked()) {
            selectedCodes.append(stock.code());
        }
    }
    return selectedCodes;
}

// 接收运行信息数据的槽函数实现
void UICThostFtdcTSRunInfoFieldTableModel::updateStocks(const QMap<QString, UICThostFtdcTSRunInfoField> &runInfoMap)
{
    qDebug() << "收到数据[debug] " << runInfoMap.size() << "个";

    // 重置模型数据
    beginResetModel();
    
    // 清空现有的股票列表
    m_stocks.clear();
    
    // 将QMap转换为QList
    m_stocks = runInfoMap.values();
    
    // 通知视图数据已更新
    endResetModel();
}

// 接收单个运行信息更新的槽函数实现
void UICThostFtdcTSRunInfoFieldTableModel::updateStock(const UICThostFtdcTSRunInfoField runInfo)
{
    qDebug() << "收到单个股票更新数据[debug]: " << runInfo.code() << " - " << runInfo.name();
    
    // 查找股票是否已存在
    QString stockCode = runInfo.code();
    int index = -1;
    
    for (int i = 0; i < m_stocks.count(); ++i) {
        if (m_stocks[i].code() == stockCode) {
            index = i;
            break;
        }
    }
    
    if (index != -1) {
        // 更新现有股票信息
        m_stocks[index] = runInfo;
        // 通知视图数据已更新
        QModelIndex modelIndex = createIndex(index, 0);
        emit dataChanged(modelIndex, modelIndex);
    } else {
        // 添加新股票信息
        beginInsertRows(QModelIndex(), m_stocks.count(), m_stocks.count());
        m_stocks.append(runInfo);
        endInsertRows();
    }
}

// 删除股票的方法实现
void UICThostFtdcTSRunInfoFieldTableModel::deleteStock(const QString &code)
{
    qDebug() << "删除股票[debug]: " << code;
    
    // 查找股票是否已存在
    int index = -1;
    
    for (int i = 0; i < m_stocks.count(); ++i) {
        if (m_stocks[i].code() == code) {
            index = i;
            break;
        }
    }
    
    if (index != -1) {
        // 删除股票信息
        beginRemoveRows(QModelIndex(), index, index);
        m_stocks.removeAt(index);
        endRemoveRows();
    }
}