import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick.LocalStorage 2.15

Window {
    id: tradingWindow
    width: 1000
    height: 800
    visible: true
    title: "股票交易系统"
    
    // 订单数据模型
    ListModel {
        id: orderListModel
    }
    
    // 当前选中的订单索引
    property int selectedOrderIndex: -1
    
    // 持仓数据模型
    ListModel {
        id: positionListModel
    }
    
    // 成交数据模型
    ListModel {
        id: tradeListModel
    }
    
    // 格式化数字为带千分位的字符串
    function formatNumber(value) {
        return parseFloat(value).toFixed(2).replace(/\B(?=(\d{3})+(?!\d))/g, ",");
    }
    
    // 窗口标题栏
    Rectangle {
        width: parent.width
        height: 45
        color: "#2196f3"
        border.color: "#1976d2"
        border.width: 1
        
        Row {
            anchors.fill: parent
            spacing: 10
            
            Text {
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.leftMargin: 15
                text: "交易终端"
                color: "white"
                font.pointSize: 16
                font.bold: true
            }
            
            Item {
                width: 10
                height: 10
                anchors.fill: parent
            }
            
            Button {
                anchors.verticalCenter: parent.verticalCenter
                anchors.right: parent.right
                anchors.rightMargin: 10
                text: "关闭"
                width: 60
                height: 30
                background: Rectangle {
                    color: "#f44336"
                    radius: 4
                }
                contentItem: Text {
                    text: "关闭"
                    color: "white"
                    font.pointSize: 12
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                onClicked: {
                    tradingWindow.visible = false
                }
            }
        }
    }
    
    // 监听资金数据更新信号
    Connections {
        target: uiClient
        onAccountCashUpdated: {
            accountText.text = account.toString();
            currentBalanceText.text = formatNumber(currentBalance);
            availableBalanceText.text = formatNumber(availableBalance);
            withdrawableBalanceText.text = formatNumber(withdrawableBalance);
        }
        onBalanceUpdated: {
            balanceAccountText.text = account.toString();
            initialBalanceText.text = formatNumber(initialBalance);
            availableBalanceInfoText.text = formatNumber(availableBalance);
            hKAvailableBalanceText.text = formatNumber(hKAvailableBalance);
            marketValueText.text = formatNumber(marketValue);
            totalAssetText.text = formatNumber(totalAsset);
            cashAssetText.text = formatNumber(cashAsset);
            withdrawableBalanceText2.text = formatNumber(withdrawableBalance);
            marginText.text = formatNumber(margin);
            availableMarginText.text = formatNumber(availableMargin);
            usedMarginByCombStrategyText.text = formatNumber(usedMarginByCombStrategy);
            normalBorrowingCashText.text = formatNumber(normalBorrowingCash);
            specialBorrowingCashText.text = formatNumber(specialBorrowingCash);
        }
        onOrderUpdated: {
            // 根据柜台订单号更新订单列表，避免重复
            var foundIndex = -1;
            for (var i = 0; i < orderListModel.count; i++) {
                if (orderListModel.get(i).orderId === orderId) {
                    foundIndex = i;
                    break;
                }
            }
            
            if (foundIndex >= 0) {
                // 如果找到相同柜台订单号的记录，更新该记录
                orderListModel.set(foundIndex, {
                    "orderTime": orderTime,
                    "symbol": symbol,
                    "side": side,
                    "price": price,
                    "orderQty": orderQty,
                    "cumQty": cumQty,
                    "leavesQty": leavesQty,
                    "orderStatus": orderStatus,
                    "clientOrderId": clientOrderId,
                    "orderId": orderId
                });
                console.log("订单更新（更新现有记录）:", orderId, "索引:", foundIndex);
            } else {
                // 如果没找到，添加新记录
                orderListModel.append({
                    "orderTime": orderTime,
                    "symbol": symbol,
                    "side": side,
                    "price": price,
                    "orderQty": orderQty,
                    "cumQty": cumQty,
                    "leavesQty": leavesQty,
                    "orderStatus": orderStatus,
                    "clientOrderId": clientOrderId,
                    "orderId": orderId
                });
                console.log("订单更新（添加新记录）:", orderId);
            }
            console.log("订单详情:", orderTime, symbol, side, price, orderQty, cumQty, leavesQty, orderStatus, clientOrderId, orderId);
        }
        onTradeUpdated: {
            // 更新成交列表
            tradeListModel.append({
                "tradeTime": tradeTime,
                "symbol": symbol,
                "side": side,
                "lastPx": lastPx,
                "lastQty": lastQty,
                "cumQty": cumQty,
                "tradeAmt": tradeAmt
            });
            console.log("成交更新:", tradeTime, symbol, side, lastPx, lastQty, cumQty, tradeAmt);
        }
        onPositionUpdated: {
            // 更新持仓列表
            var foundIndex = -1;
            for (var i = 0; i < positionListModel.count; i++) {
                if (positionListModel.get(i).symbol === symbol) {
                    foundIndex = i;
                    break;
                }
            }
            
            if (foundIndex >= 0) {
                // 如果找到相同证券代码的记录，更新该记录
                positionListModel.set(foundIndex, {
                    "symbol": symbol,
                    "securityAccount": securityAccount,
                    "availableQty": availableQty,
                    "lastestQty": lastestQty,
                    "frozenQty": frozenQty,
                    "costPrice": costPrice,
                    "profitAndLoss": profitAndLoss,
                    "marketValue": marketValue
                });
                console.log("持仓更新（更新现有记录）:", symbol, "索引:", foundIndex);
            } else {
                // 如果没找到，添加新记录
                positionListModel.append({
                    "symbol": symbol,
                    "securityAccount": securityAccount,
                    "availableQty": availableQty,
                    "lastestQty": lastestQty,
                    "frozenQty": frozenQty,
                    "costPrice": costPrice,
                    "profitAndLoss": profitAndLoss,
                    "marketValue": marketValue
                });
                console.log("持仓更新（添加新记录）:", symbol);
            }
            console.log("持仓详情:", symbol, securityAccount, availableQty, lastestQty, frozenQty, costPrice, profitAndLoss, marketValue);
        }
    }
    
    // 主内容区域
    Rectangle {
        anchors.top: parent.top
        anchors.topMargin: 45
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        color: "#ffffff"
        border.color: "#e0e0e0"
        border.width: 1
        
        // 水平分割布局：左侧资金相关，右侧交易相关
        SplitView {
            anchors.fill: parent
            orientation: Qt.Horizontal
            
            // 左侧：资金面板 + 资金划转面板
            Rectangle {
                SplitView.minimumWidth: 350
                SplitView.preferredWidth: 350
                color: "#ffffff"
                border.color: "#e0e0e0"
                border.width: 1
                
                Column {
                    anchors.fill: parent
                    spacing: 10
                    anchors.margins: 10
                    
                    // 资金面板
                    Rectangle {
                        width: parent.width
                        height: 200
                        color: "#f5f5f5"
                        border.color: "#e0e0e0"
                        border.width: 1
                        radius: 3
                        
                        Column {
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 10
                            
                            Text {
                                text: "资金面板"
                                font.bold: true
                                font.pointSize: 14
                                color: "#2196f3"
                            }
                            
                            Row {
                                spacing: 10
                                
                                Button {
                                    text: "查询资金"
                                    font.pointSize: 11
                                    implicitWidth: 80
                                    implicitHeight: 28
                                    background: Rectangle {
                                        color: parent.pressed ? "#1976d2" : (parent.hovered ? "#42a5f5" : "#2196f3")
                                        radius: 3
                                        border.color: "#1976d2"
                                        border.width: 1
                                    }
                                    contentItem: Text {
                                        text: parent.text
                                        color: "white"
                                        font: parent.font
                                        horizontalAlignment: Text.AlignHCenter
                                        verticalAlignment: Text.AlignVCenter
                                    }
                                    onClicked: {
                                        uiClient.queryAccountCash();
                                    }
                                }
                            }
                            
                            GridLayout {
                                columns: 2
                                rowSpacing: 8
                                columnSpacing: 10
                                
                                Text {
                                    text: "资金账号："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: accountText
                                    text: "0"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "资金余额："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: currentBalanceText
                                    text: "0.00"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "可用资金："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: availableBalanceText
                                    text: "0.00"
                                    color: "#4caf50"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "可取资金："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: withdrawableBalanceText
                                    text: "0.00"
                                    color: "#2196f3"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                            }
                        }
                    }
                    
                    // 资金信息面板
                    Rectangle {
                        width: parent.width
                        height: 350
                        color: "#f5f5f5"
                        border.color: "#e0e0e0"
                        border.width: 1
                        radius: 3
                        
                        Column {
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 10
                            
                            Text {
                                text: "资金信息面板"
                                font.bold: true
                                font.pointSize: 14
                                color: "#ff9800"
                            }
                            
                            Row {
                                spacing: 10
                                
                                Button {
                                    text: "查询资金信息"
                                    font.pointSize: 11
                                    implicitWidth: 100
                                    implicitHeight: 28
                                    background: Rectangle {
                                        color: parent.pressed ? "#ff6f00" : (parent.hovered ? "#ff9800" : "#ffb74d")
                                        radius: 3
                                        border.color: "#ff6f00"
                                        border.width: 1
                                    }
                                    contentItem: Text {
                                        text: parent.text
                                        color: "white"
                                        font: parent.font
                                        horizontalAlignment: Text.AlignHCenter
                                        verticalAlignment: Text.AlignVCenter
                                    }
                                    onClicked: {
                                        uiClient.queryBalance();
                                    }
                                }
                            }
                            
                            GridLayout {
                                columns: 2
                                rowSpacing: 8
                                columnSpacing: 10
                                
                                Text {
                                    text: "账号："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: balanceAccountText
                                    text: "0"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "初始余额："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: initialBalanceText
                                    text: "0.00"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "可用余额："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: availableBalanceInfoText
                                    text: "0.00"
                                    color: "#4caf50"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "沪深可用余额："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: hKAvailableBalanceText
                                    text: "0.00"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "市值："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: marketValueText
                                    text: "0.00"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "总资产："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: totalAssetText
                                    text: "0.00"
                                    color: "#2196f3"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "现金资产："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: cashAssetText
                                    text: "0.00"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "可取余额："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: withdrawableBalanceText2
                                    text: "0.00"
                                    color: "#ff9800"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "保证金："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: marginText
                                    text: "0.00"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "可用保证金："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: availableMarginText
                                    text: "0.00"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "组合策略占用保证金："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: usedMarginByCombStrategyText
                                    text: "0.00"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "普通过融资："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: normalBorrowingCashText
                                    text: "0.00"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                                
                                Text {
                                    text: "专项融资："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                Text {
                                    id: specialBorrowingCashText
                                    text: "0.00"
                                    color: "#212121"
                                    font.pointSize: 12
                                    font.bold: true
                                }
                            }
                        }
                    }
                    
                    // 双中心资金调拨面板
                    Rectangle {
                        width: parent.width
                        height: 350
                        color: "#f5f5f5"
                        border.color: "#e0e0e0"
                        border.width: 1
                        radius: 3
                        
                        Column {
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 10
                            
                            Text {
                                text: "双中心资金调拨"
                                font.bold: true
                                font.pointSize: 14
                                color: "#2196f3"
                            }
                            
                            Column {
                                spacing: 8
                                
                                Text {
                                    text: "调拨方向："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                ComboBox {
                                    id: transferSideComboBox
                                    width: parent.width - 10
                                    model: ["划入资金", "划出资金"]
                                    currentIndex: 0
                                }
                                
                                Text {
                                    text: "调拨金额："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                TextField {
                                    id: transferAmountTextField
                                    width: parent.width - 10
                                    placeholderText: "请输入金额"
                                    validator: DoubleValidator {}
                                }
                                
                                Text {
                                    text: "调拨类型："
                                    color: "#616161"
                                    font.pointSize: 12
                                }
                                ComboBox {
                                    id: transferTypeComboBox
                                    width: parent.width - 10
                                    model: ["主柜台资金调拨", "双中心资金调拨"]
                                    currentIndex: 1
                                }
                                
                                Button {
                                    text: "划转"
                                    width: 100
                                    height: 30
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    background: Rectangle {
                                        color: "#4caf50"
                                        radius: 4
                                    }
                                    contentItem: Text {
                                        text: "划转"
                                        color: "white"
                                        font.pointSize: 12
                                        horizontalAlignment: Text.AlignHCenter
                                        verticalAlignment: Text.AlignVCenter
                                    }
                                    onClicked: {
                                        var side = transferSideComboBox.currentIndex + 1;
                                        var amount = parseFloat(transferAmountTextField.text);
                                        var transferCashType = transferTypeComboBox.currentIndex + 1;
                                        
                                        if (isNaN(amount) || amount <= 0) {
                                            console.log("调拨金额无效");
                                            return;
                                        }
                                        
                                        console.log("调拨方向:", side, "调拨金额:", amount, "调拨类型:", transferCashType);
                                        uiClient.transferCash(side, amount, transferCashType);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            
            // 右侧：下单面板 + 持仓面板 + 成交与订单面板
            Rectangle {
                color: "#ffffff"
                border.color: "#e0e0e0"
                border.width: 1
                
                Column {
                    anchors.fill: parent
                    spacing: 10
                    anchors.margins: 10
                    
                    // 上半部分：下单面板 + 持仓面板（水平分割）
                    SplitView {
                        width: parent.width
                        height: 270
                        orientation: Qt.Horizontal
                        
                        // 下单面板
                        Rectangle {
                            SplitView.minimumWidth: 300
                            SplitView.preferredWidth: 300
                            color: "#f5f5f5"
                            border.color: "#e0e0e0"
                            border.width: 1
                            radius: 3
                            
                            Column {
                                anchors.fill: parent
                                anchors.margins: 10
                                spacing: 10
                                
                                Text {
                                    text: "下单面板"
                                    font.bold: true
                                    font.pointSize: 14
                                    color: "#2196f3"
                                }
                                
                                GridLayout {
                                    columns: 2
                                    rowSpacing: 10
                                    columnSpacing: 10
                                    
                                    Text {
                                        text: "证券代码："
                                        width: 80
                                        color: "#616161"
                                        font.pointSize: 12
                                    }
                                    TextField {
                                        id: stockCodeInput
                                        width: 210
                                        placeholderText: "请输入证券代码"
                                    }
                                    
                                    Text {
                                        text: "买卖方向："
                                        width: 80
                                        color: "#616161"
                                        font.pointSize: 12
                                    }
                                    ComboBox {
                                        width: 210
                                        model: ["买入", "卖出"]
                                        currentIndex: 0
                                    }
                                    
                                    Text {
                                        text: "委托价格："
                                        width: 80
                                        color: "#616161"
                                        font.pointSize: 12
                                    }
                                    Row {
                                        ComboBox {
                                            width: 60
                                            model: ["限价", "市价", "最优五档", "最优十档"]
                                            currentIndex: 0
                                        }
                                        TextField {
                                            id: priceInput
                                            width: 150
                                            placeholderText: "请输入价格"
                                        }
                                    }
                                    
                                    Text {
                                        text: "委托数量："
                                        width: 80
                                        color: "#616161"
                                        font.pointSize: 12
                                    }
                                    TextField {
                                        id: volumeInput
                                        width: 210
                                        placeholderText: "请输入数量"
                                    }
                                }
                                
                                Row {
                                    spacing: 10
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    
                                    Button {
                                        text: "买入"
                                        width: 100
                                        height: 40
                                        background: Rectangle {
                                            color: "#4caf50"
                                            radius: 4
                                        }
                                        contentItem: Text {
                                            text: "买入"
                                            color: "white"
                                            font.pointSize: 12
                                            horizontalAlignment: Text.AlignHCenter
                                            verticalAlignment: Text.AlignVCenter
                                        }
                                        onClicked: {
                                            var symbol = stockCodeInput.text;
                                            var price = parseFloat(priceInput.text);
                                            var volume = parseInt(volumeInput.text);
                                            
                                            if (symbol === "") {
                                                console.log("错误: 请输入证券代码");
                                                return;
                                            }
                                            if (isNaN(price) || price <= 0) {
                                                console.log("错误: 请输入有效的价格");
                                                return;
                                            }
                                            if (isNaN(volume) || volume <= 0) {
                                                console.log("错误: 请输入有效的数量");
                                                return;
                                            }
                                            
                                            var result = uiClient.buyStock(symbol, price, volume);
                                            console.log(result);
                                        }
                                    }
                                    
                                    Button {
                                        text: "卖出"
                                        width: 100
                                        height: 40
                                        background: Rectangle {
                                            color: "#f44336"
                                            radius: 4
                                        }
                                        contentItem: Text {
                                            text: "卖出"
                                            color: "white"
                                            font.pointSize: 12
                                            horizontalAlignment: Text.AlignHCenter
                                            verticalAlignment: Text.AlignVCenter
                                        }
                                        onClicked: {
                                            var symbol = stockCodeInput.text;
                                            var price = parseFloat(priceInput.text);
                                            var volume = parseInt(volumeInput.text);
                                            
                                            if (symbol === "") {
                                                console.log("错误: 请输入证券代码");
                                                return;
                                            }
                                            if (isNaN(price) || price <= 0) {
                                                console.log("错误: 请输入有效的价格");
                                                return;
                                            }
                                            if (isNaN(volume) || volume <= 0) {
                                                console.log("错误: 请输入有效的数量");
                                                return;
                                            }
                                            
                                            var result = uiClient.sellStock(symbol, price, volume);
                                            console.log(result);
                                        }
                                    }
                                    
                                    Button {
                                        text: "撤单"
                                        width: 100
                                        height: 40
                                        background: Rectangle {
                                            color: "#ff9800"
                                            radius: 4
                                        }
                                        contentItem: Text {
                                            text: "撤单"
                                            color: "white"
                                            font.pointSize: 12
                                            horizontalAlignment: Text.AlignHCenter
                                            verticalAlignment: Text.AlignVCenter
                                        }
                                        onClicked: {
                                            if (selectedOrderIndex < 0) {
                                                console.log("错误: 请先选择要撤单的订单");
                                                return;
                                            }
                                            
                                            var orderData = orderListModel.get(selectedOrderIndex);
                                            var clientOrderId = orderData.clientOrderId;
                                            var orderId = orderData.orderId;
                                            
                                            console.log("撤单 - 客户订单号:", clientOrderId, "柜台订单号:", orderId);
                                            
                                            var result = uiClient.cancelOrderById(clientOrderId, orderId);
                                            console.log(result);
                                        }
                                    }
                                }
                            }
                        }
                        
                        // 持仓面板
                        Rectangle {
                            SplitView.minimumWidth: 300
                            SplitView.preferredWidth: 300
                            color: "#f5f5f5"
                            border.color: "#e0e0e0"
                            border.width: 1
                            radius: 3
                            
                            Column {
                                anchors.fill: parent
                                anchors.margins: 10
                                spacing: 10
                                
                                Text {
                                    text: "持仓面板"
                                    font.bold: true
                                    font.pointSize: 14
                                    color: "#2196f3"
                                }
                                
                                // 持仓表格 - 表头
                                Rectangle {
                                    width: parent.width
                                    height: 35
                                    color: "#f5f5f5"
                                    border.color: "#d0d0d0"
                                    border.width: 1
                                    
                                    GridLayout {
                                        anchors.fill: parent
                                        anchors.margins: 1
                                        columns: 8
                                        rowSpacing: 1
                                        columnSpacing: 1
                                        
                                        Rectangle {
                                            Layout.fillWidth: true
                                            Layout.fillHeight: true
                                            color: "transparent"
                                            
                                            Text {
                                                anchors.centerIn: parent
                                                text: "证券代码"
                                                font.pointSize: 11
                                                font.bold: true
                                                color: "#1976d2"
                                                horizontalAlignment: Text.AlignHCenter
                                                verticalAlignment: Text.AlignVCenter
                                            }
                                        }
                                        Rectangle {
                                            Layout.fillWidth: true
                                            Layout.fillHeight: true
                                            color: "transparent"
                                            
                                            Text {
                                                anchors.centerIn: parent
                                                text: "证券账号"
                                                font.pointSize: 11
                                                font.bold: true
                                                color: "#1976d2"
                                                horizontalAlignment: Text.AlignHCenter
                                                verticalAlignment: Text.AlignVCenter
                                            }
                                        }
                                        Rectangle {
                                            Layout.fillWidth: true
                                            Layout.fillHeight: true
                                            color: "transparent"
                                            
                                            Text {
                                                anchors.centerIn: parent
                                                text: "可用数量"
                                                font.pointSize: 11
                                                font.bold: true
                                                color: "#1976d2"
                                                horizontalAlignment: Text.AlignHCenter
                                                verticalAlignment: Text.AlignVCenter
                                            }
                                        }
                                        Rectangle {
                                            Layout.fillWidth: true
                                            Layout.fillHeight: true
                                            color: "transparent"
                                            
                                            Text {
                                                anchors.centerIn: parent
                                                text: "最新数量"
                                                font.pointSize: 11
                                                font.bold: true
                                                color: "#1976d2"
                                                horizontalAlignment: Text.AlignHCenter
                                                verticalAlignment: Text.AlignVCenter
                                            }
                                        }
                                        Rectangle {
                                            Layout.fillWidth: true
                                            Layout.fillHeight: true
                                            color: "transparent"
                                            
                                            Text {
                                                anchors.centerIn: parent
                                                text: "冻结数量"
                                                font.pointSize: 11
                                                font.bold: true
                                                color: "#1976d2"
                                                horizontalAlignment: Text.AlignHCenter
                                                verticalAlignment: Text.AlignVCenter
                                            }
                                        }
                                        Rectangle {
                                            Layout.fillWidth: true
                                            Layout.fillHeight: true
                                            color: "transparent"
                                            
                                            Text {
                                                anchors.centerIn: parent
                                                text: "成本价"
                                                font.pointSize: 11
                                                font.bold: true
                                                color: "#1976d2"
                                                horizontalAlignment: Text.AlignHCenter
                                                verticalAlignment: Text.AlignVCenter
                                            }
                                        }
                                        Rectangle {
                                            Layout.fillWidth: true
                                            Layout.fillHeight: true
                                            color: "transparent"
                                            
                                            Text {
                                                anchors.centerIn: parent
                                                text: "损益"
                                                font.pointSize: 11
                                                font.bold: true
                                                color: "#1976d2"
                                                horizontalAlignment: Text.AlignHCenter
                                                verticalAlignment: Text.AlignVCenter
                                            }
                                        }
                                        Rectangle {
                                            Layout.fillWidth: true
                                            Layout.fillHeight: true
                                            color: "transparent"
                                            
                                            Text {
                                                anchors.centerIn: parent
                                                text: "市值"
                                                font.pointSize: 11
                                                font.bold: true
                                                color: "#1976d2"
                                                horizontalAlignment: Text.AlignHCenter
                                                verticalAlignment: Text.AlignVCenter
                                            }
                                        }
                                    }
                                }
                                
                                // 持仓列表
                                ListView {
                                    anchors.top: parent.top
                                    anchors.topMargin: 35
                                    anchors.left: parent.left
                                    anchors.right: parent.right
                                    anchors.bottom: parent.bottom
                                    anchors.margins: 5
                                    model: positionListModel
                                    clip: true
                                    delegate: Rectangle {
                                        width: parent.width
                                        height: 32
                                        color: index % 2 === 0 ? "#ffffff" : "#fafafa"
                                        
                                        MouseArea {
                                            anchors.fill: parent
                                            hoverEnabled: true
                                            onEntered: parent.color = "#e3f2fd"
                                            onExited: parent.color = index % 2 === 0 ? "#ffffff" : "#fafafa"
                                        }
                                        
                                        Rectangle {
                                            anchors.fill: parent
                                            color: "transparent"
                                            border.color: "#f0f0f0"
                                            border.width: 1
                                        }
                                        
                                        GridLayout {
                                            anchors.fill: parent
                                            anchors.margins: 1
                                            columns: 8
                                            rowSpacing: 0
                                            columnSpacing: 1
                                            
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: model.symbol
                                                    font.pointSize: 10
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: model.securityAccount
                                                    font.pointSize: 10
                                                    color: "#333333"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: model.availableQty
                                                    font.pointSize: 10
                                                    color: "#333333"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: model.lastestQty
                                                    font.pointSize: 10
                                                    color: "#333333"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: model.frozenQty
                                                    font.pointSize: 10
                                                    color: "#333333"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: model.costPrice.toFixed(2)
                                                    font.pointSize: 10
                                                    color: "#333333"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: model.profitAndLoss.toFixed(2)
                                                    font.pointSize: 10
                                                    color: model.profitAndLoss >= 0 ? "#4caf50" : "#f44336"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: model.marketValue.toFixed(2)
                                                    font.pointSize: 10
                                                    color: "#333333"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    
                    // 下半部分：成交面板和订单面板（水平分割）
                    SplitView {
                        width: parent.width
                        height: parent.height - 280
                        orientation: Qt.Horizontal
                        
                        // 左侧：成交面板
                        Rectangle {
                            SplitView.minimumWidth: 400
                            SplitView.preferredWidth: 400
                            color: "#f5f5f5"
                            border.color: "#e0e0e0"
                            border.width: 1
                            radius: 3
                            
                            Column {
                                anchors.fill: parent
                                anchors.margins: 10
                                spacing: 10
                                
                                Text {
                                    text: "成交面板"
                                    font.bold: true
                                    font.pointSize: 14
                                    color: "#2196f3"
                                }
                                
                                Rectangle {
                                    width: parent.width
                                    height: parent.height - 30
                                    color: "#ffffff"
                                    border.color: "#e0e0e0"
                                    border.width: 1
                                    radius: 3
                                    
                                    // 成交表格 - 表头
                                    Rectangle {
                                        width: parent.width
                                        height: 35
                                        color: "#f5f5f5"
                                        border.color: "#d0d0d0"
                                        border.width: 1
                                        
                                        GridLayout {
                                            anchors.fill: parent
                                            anchors.margins: 1
                                            columns: 7
                                            rowSpacing: 1
                                            columnSpacing: 1
                                            
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "成交时间"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "证券代码"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "交易方向"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "成交价格"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "成交数量"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "累计成交"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "成交金额"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                        }
                                    }
                                    
                                    // 成交列表
                                    ListView {
                                        anchors.top: parent.top
                                        anchors.topMargin: 35
                                        anchors.left: parent.left
                                        anchors.right: parent.right
                                        anchors.bottom: parent.bottom
                                        anchors.margins: 5
                                        model: tradeListModel
                                        clip: true
                                        delegate: Rectangle {
                                            width: parent.width
                                            height: 32
                                            color: index % 2 === 0 ? "#ffffff" : "#fafafa"
                                            
                                            MouseArea {
                                                anchors.fill: parent
                                                hoverEnabled: true
                                                onEntered: parent.color = "#e3f2fd"
                                                onExited: parent.color = index % 2 === 0 ? "#ffffff" : "#fafafa"
                                            }
                                            
                                            Rectangle {
                                                anchors.fill: parent
                                                color: "transparent"
                                                border.color: "#f0f0f0"
                                                border.width: 1
                                            }
                                            
                                            GridLayout {
                                                anchors.fill: parent
                                                anchors.margins: 1
                                                columns: 7
                                                rowSpacing: 0
                                                columnSpacing: 1
                                                
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.tradeTime
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.symbol
                                                        font.pointSize: 10
                                                        font.bold: true
                                                        color: "#1976d2"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.side
                                                        font.pointSize: 10
                                                        font.bold: true
                                                        color: model.side === "买入" ? "#4caf50" : "#f44336"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.lastPx.toFixed(2)
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.lastQty
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.cumQty
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.tradeAmt.toFixed(2)
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        
                        // 右侧：订单面板
                        Rectangle {
                            SplitView.minimumWidth: 400
                            SplitView.preferredWidth: 400
                            color: "#f5f5f5"
                            border.color: "#e0e0e0"
                            border.width: 1
                            radius: 3
                            
                            Column {
                                anchors.fill: parent
                                anchors.margins: 10
                                spacing: 10
                                
                                Text {
                                    text: "订单面板"
                                    font.bold: true
                                    font.pointSize: 14
                                    color: "#2196f3"
                                }
                                
                                Rectangle {
                                    width: parent.width
                                    height: parent.height - 30
                                    color: "#ffffff"
                                    border.color: "#e0e0e0"
                                    border.width: 1
                                    radius: 3
                                    
                                    // 订单表格 - 表头
                                    Rectangle {
                                        width: parent.width
                                        height: 35
                                        color: "#f5f5f5"
                                        border.color: "#d0d0d0"
                                        border.width: 1
                                        
                                        GridLayout {
                                            anchors.fill: parent
                                            anchors.margins: 1
                                            columns: 10
                                            rowSpacing: 1
                                            columnSpacing: 1
                                            
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "委托时间"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "证券代码"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "交易方向"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "委托价格"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "委托数量"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "累计成交"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "剩余数量"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "客户订单号"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "柜台订单号"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                            Rectangle {
                                                Layout.fillWidth: true
                                                Layout.fillHeight: true
                                                color: "transparent"
                                                
                                                Text {
                                                    anchors.centerIn: parent
                                                    text: "订单状态"
                                                    font.pointSize: 11
                                                    font.bold: true
                                                    color: "#1976d2"
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                        }
                                    }
                                    
                                    // 订单列表
                                    ListView {
                                        anchors.top: parent.top
                                        anchors.topMargin: 35
                                        anchors.left: parent.left
                                        anchors.right: parent.right
                                        anchors.bottom: parent.bottom
                                        anchors.margins: 5
                                        model: orderListModel
                                        clip: true
                                        delegate: Rectangle {
                                            width: parent.width
                                            height: 32
                                            color: {
                                                if (index === selectedOrderIndex) {
                                                    return "#bbdefb"; // 选中颜色
                                                } else {
                                                    return index % 2 === 0 ? "#ffffff" : "#fafafa";
                                                }
                                            }
                                            
                                            MouseArea {
                                                anchors.fill: parent
                                                hoverEnabled: true
                                                onEntered: {
                                                    if (index !== selectedOrderIndex) {
                                                        parent.color = "#e3f2fd";
                                                    }
                                                }
                                                onExited: {
                                                    if (index !== selectedOrderIndex) {
                                                        parent.color = index % 2 === 0 ? "#ffffff" : "#fafafa";
                                                    }
                                                }
                                                onClicked: {
                                                    selectedOrderIndex = index;
                                                    console.log("选中订单索引:", index, "客户订单号:", model.clientOrderId, "柜台订单号:", model.orderId);
                                                }
                                            }
                                            
                                            Rectangle {
                                                anchors.fill: parent
                                                color: "transparent"
                                                border.color: "#f0f0f0"
                                                border.width: 1
                                            }
                                            
                                            GridLayout {
                                                anchors.fill: parent
                                                anchors.margins: 1
                                                columns: 10
                                                rowSpacing: 0
                                                columnSpacing: 1
                                                
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.orderTime
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.symbol
                                                        font.pointSize: 10
                                                        font.bold: true
                                                        color: "#1976d2"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.side
                                                        font.pointSize: 10
                                                        font.bold: true
                                                        color: model.side === "买入" ? "#4caf50" : "#f44336"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.price.toFixed(2)
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.orderQty
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.cumQty
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.leavesQty
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.clientOrderId
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.orderId
                                                        font.pointSize: 10
                                                        color: "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                                Rectangle {
                                                    Layout.fillWidth: true
                                                    Layout.fillHeight: true
                                                    color: "transparent"
                                                    
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: model.orderStatus
                                                        font.pointSize: 10
                                                        font.bold: true
                                                        color: model.orderStatus === "已成交" ? "#4caf50" : 
                                                                model.orderStatus === "已撤销" ? "#ff9800" :
                                                                model.orderStatus === "已拒绝" ? "#f44336" : "#333333"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}