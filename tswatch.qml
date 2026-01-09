import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.Material 2.15
import QtQuick.Layouts 1.15
import QtQuick.LocalStorage 2.15
import QtQml.Models 2.15

Item {
    id: window
    width: 1200
    height: 800
    
    // 设置Material样式
    Material.theme: Material.Light
    Material.accent: Material.Indigo

    // 主内容区域
    Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: buttonBar.top
        color: "#ffffff"
        border.color: "#e0e0e0"
        border.width: 1

        // 表格视图 - 使用ListView模拟
        Column {
            anchors.fill: parent
            anchors.margins: 10
            spacing: 5
            
            // 表头
            Rectangle {
                height: 35
                width: parent.width
                color: "#2196f3"
                border.color: "#1976d2"
                border.width: 1
                radius: 2
                
                Row {
                    spacing: 0
                    width: parent.width
                    height: parent.height
                    
                    // 复选框标题
                    Rectangle {
                        width: 45
                        height: parent.height
                        color: "#2196f3"
                        border.color: "#1976d2"
                        border.width: 1
                    }
                    
                    // 证券代码标题
                    Rectangle {
                        width: 100
                        height: parent.height
                        color: "#2196f3"
                        border.color: "#1976d2"
                        border.width: 1
                        
                        Text {
                            anchors.centerIn: parent
                            text: "证券代码"
                            font.bold: true
                            color: "#ffffff"
                            font.pointSize: 11
                        }
                    }
                    
                    // 证券名称标题
                    Rectangle {
                        width: 120
                        height: parent.height
                        color: "#2196f3"
                        border.color: "#1976d2"
                        border.width: 1
                        
                        Text {
                            anchors.centerIn: parent
                            text: "证券名称"
                            font.bold: true
                            color: "#ffffff"
                            font.pointSize: 11
                        }
                    }
                    
                    // 状态标题
                    Rectangle {
                        width: 100
                        height: parent.height
                        color: "#2196f3"
                        border.color: "#1976d2"
                        border.width: 1
                        
                        Text {
                            anchors.centerIn: parent
                            text: "状态"
                            font.bold: true
                            color: "#ffffff"
                            font.pointSize: 11
                        }
                    }
                    
                    // 涨跌幅标题
                    Rectangle {
                        width: 80
                        height: parent.height
                        color: "#2196f3"
                        border.color: "#1976d2"
                        border.width: 1
                        
                        Text {
                            anchors.centerIn: parent
                            text: "涨跌幅"
                            font.bold: true
                            color: "#ffffff"
                            font.pointSize: 11
                        }
                    }
                    
                    // 委托数量标题
                    Rectangle {
                        width: 100
                        height: parent.height
                        color: "#2196f3"
                        border.color: "#1976d2"
                        border.width: 1
                        
                        Text {
                            anchors.centerIn: parent
                            text: "委托数量"
                            font.bold: true
                            color: "#ffffff"
                            font.pointSize: 11
                        }
                    }
                    
                    // 成交数量标题
                    Rectangle {
                        width: 100
                        height: parent.height
                        color: "#2196f3"
                        border.color: "#1976d2"
                        border.width: 1
                        
                        Text {
                            anchors.centerIn: parent
                            text: "成交数量"
                            font.bold: true
                            color: "#ffffff"
                            font.pointSize: 11
                        }
                    }
                    
                    // 撤单数量标题
                    Rectangle {
                        width: 100
                        height: parent.height
                        color: "#2196f3"
                        border.color: "#1976d2"
                        border.width: 1
                        
                        Text {
                            anchors.centerIn: parent
                            text: "撤单数量"
                            font.bold: true
                            color: "#ffffff"
                            font.pointSize: 11
                        }
                    }
                    
                    // 买入价格标题
                    Rectangle {
                        width: 100
                        height: parent.height
                        color: "#2196f3"
                        border.color: "#1976d2"
                        border.width: 1
                        
                        Text {
                            anchors.centerIn: parent
                            text: "买入价格"
                            font.bold: true
                            color: "#ffffff"
                            font.pointSize: 11
                        }
                    }
                }
            }
            
            // 表格内容
            ListView {
                id: tableView
                height: parent.height - 35 - 5  // 减去表头高度和间距
                width: parent.width
                clip: true
                model: stockModel
                
                // 设置当前索引为-1（无选中）
                currentIndex: -1
                
                // 行高亮代理
                highlight: Rectangle {
                    height: 32
                    width: tableView.width
                    color: "#bbdefb"
                    border.width: 1
                    border.color: "#90caf9"
                }
                
                delegate: Rectangle {
                    id: rowItem
                    height: 32
                    width: tableView.width
                    border.width: 1
                    border.color: "#e0e0e0"
                    
                    // 设置默认背景颜色，增强交替行的对比度
                    color: index % 2 === 0 ? "#ffffff" : "#f5f5f5"
                    
                    // 添加状态变化动画
                    Behavior on color {
                        ColorAnimation { duration: 150 }
                    }
                    
                    // 添加MouseArea来检测鼠标悬停和双击
                    MouseArea {
                        anchors.fill: parent
                        hoverEnabled: true
                        
                        onEntered: {
                            // 鼠标进入时改变背景色
                            rowItem.color = "#e3f2fd"
                            tableView.currentIndex = index
                        }
                        
                        onExited: {
                            // 鼠标离开时恢复背景色
                            if (index % 2 === 0) {
                                rowItem.color = "#ffffff"
                            } else {
                                rowItem.color = "#f5f5f5"
                            }
                            tableView.currentIndex = -1
                        }
                        
                        onDoubleClicked: {
                            // 双击时弹出修改参数界面
                            var stockCode = model.code
                            // 检查策略状态
                            if (model.status === "运行中") {
                                // 运行中的策略不允许修改
                                Qt.createQmlObject('import QtQuick 2.15; import QtQuick.Controls 2.15; Rectangle { width: 300; height: 150; color: "white"; border.color: "#ccc"; border.width: 1; radius: 5; anchors.centerIn: window; visible: true; z: 1000; Label { text: "运行中的策略无法修改"; anchors.centerIn: parent; font.pixelSize: 14 } Button { text: "确定"; width: 80; height: 30; anchors.bottom: parent.bottom; anchors.bottomMargin: 20; anchors.horizontalCenter: parent.horizontalCenter; onClicked: parent.visible = false } }', window)
                                return
                            }
                            if (stockCode) {
                                // 获取配置信息
                                var config = uiClient.getConfigByCode(stockCode)
                                if (config) {
                                    // 创建参数窗口
                                    var tsparamWindow = Qt.createComponent("tsparam.qml")
                                    if (tsparamWindow.status === Component.Ready) {
                                        // 创建窗口实例时传递配置数据
                                        var windowInstance = tsparamWindow.createObject(window, {configModel: config})
                                        if (windowInstance) {
                                            // 显示窗口
                                            windowInstance.visible = true
                                        }
                                    }
                                }
                            }
                        }
                    }
                    
                    Row {
                        spacing: 0
                        width: parent.width
                        height: parent.height
                        
                        // 复选框列
                        Rectangle {
                            width: 45
                            height: parent.height
                            color: "transparent"
                            
                            CheckBox {
                                anchors.centerIn: parent
                                checked: model.checked
                                onClicked: {
                                    if (stockModel && index >= 0 && index < stockModel.count()) {
                                        stockModel.setProperty(index, "checked", checked)
                                    }
                                }
                            }
                        }
                        
                        // 证券代码列
                        Rectangle {
                            width: 100
                            height: parent.height
                            color: "transparent"
                            
                            Text {
                                anchors.centerIn: parent
                                text: model.code || ""
                                color: "#212121"
                                font.pointSize: 10
                            }
                        }
                        
                        // 证券名称列
                        Rectangle {
                            width: 120
                            height: parent.height
                            color: "transparent"
                            
                            Text {
                                anchors.centerIn: parent
                                text: model.name || ""
                                color: "#212121"
                                font.pointSize: 10
                            }
                        }
                        
                        // 状态列
                        Rectangle {
                            width: 100
                            height: parent.height
                            color: "transparent"
                            
                            Row {
                                spacing: 5
                                anchors.centerIn: parent
                                
                                Rectangle {
                                    width: 10
                                    height: 10
                                    radius: 5
                                    color: model.status === "运行中" ? "#4caf50" : "#f44336"
                                }
                                
                                Text {
                                    text: model.status || ""
                                    color: model.status === "运行中" ? "#4caf50" : "#f44336"
                                    font.pointSize: 10
                                }
                            }
                        }
                        
                        // 涨跌幅列
                        Rectangle {
                            width: 80
                            height: parent.height
                            color: "transparent"
                            
                            Text {
                                anchors.centerIn: parent
                                text: model.change ? model.change.toFixed(2) + "%" : "0.00%"
                                color: model.change >= 0 ? "#f44336" : "#4caf50"
                                font.weight: Font.Bold
                                font.pointSize: 10
                            }
                        }
                        
                        // 委托数量列
                        Rectangle {
                            width: 100
                            height: parent.height
                            color: "transparent"
                            
                            Text {
                                anchors.centerIn: parent
                                text: model.orderQty || 0
                                color: "#212121"
                                font.pointSize: 10
                            }
                        }
                        
                        // 成交数量列
                        Rectangle {
                            width: 100
                            height: parent.height
                            color: "transparent"
                            
                            Text {
                                anchors.centerIn: parent
                                text: model.tradeQty || 0
                                color: "#212121"
                                font.pointSize: 10
                            }
                        }
                        
                        // 撤单数量列
                        Rectangle {
                            width: 100
                            height: parent.height
                            color: "transparent"
                            
                            Text {
                                anchors.centerIn: parent
                                text: model.cancelQty || 0
                                color: "#212121"
                                font.pointSize: 10
                            }
                        }
                        
                        // 买入价格列
                        Rectangle {
                            width: 100
                            height: parent.height
                            color: "transparent"
                            
                            Text {
                                anchors.centerIn: parent
                                text: model.buyPrice ? model.buyPrice.toFixed(2) : "0.00"
                                color: "#212121"
                                font.pointSize: 10
                            }
                        }
                    }
                }
            }
        }
    }
    
    // 底部按钮栏
    Rectangle {
        id: buttonBar
        height: 60
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 5
        anchors.left: parent.left
        anchors.leftMargin: 10
        anchors.right: parent.right
        anchors.rightMargin: 10
        color: "#e3f2fd"
        border.color: "#bbdefb"
        border.width: 1
        radius: 3
        
        Row {
            anchors.fill: parent
            anchors.margins: 10
            spacing: 10
            
            Button {
                id: selectAllBtn
                text: "全选"
                width: 80
                height: 40
                Material.background: Material.Blue
                Material.foreground: "white"
                
                // 添加按钮悬停效果
                hoverEnabled: true
                background: Rectangle {
                    id: selectAllBg
                    color: selectAllBtn.down ? "#1e88e5" : 
                           selectAllBtn.hovered ? "#42a5f5" : "#2196f3"
                    radius: 3
                }
                
                onClicked: {
                    if (stockModel) {
                        stockModel.selectAll(true)
                    }
                }
            }
            
            Button {
                id: selectInverseBtn
                text: "反选"
                width: 80
                height: 40
                Material.background: Material.Purple
                Material.foreground: "white"
                
                // 添加按钮悬停效果
                hoverEnabled: true
                background: Rectangle {
                    id: selectInverseBg
                    color: selectInverseBtn.down ? "#7b1fa2" : 
                           selectInverseBtn.hovered ? "#ab47bc" : "#9c27b0"
                    radius: 3
                }
                
                onClicked: {
                    if (stockModel) {
                        stockModel.selectInverse()
                    }
                }
            }
            
            Button {
                id: startStrategyBtn
                text: "启动策略"
                width: 110
                height: 40
                Material.background: Material.Green
                Material.foreground: "white"
                
                // 添加按钮悬停效果
                hoverEnabled: true
                background: Rectangle {
                    id: startStrategyBg
                    color: startStrategyBtn.down ? "#2e7d32" : 
                           startStrategyBtn.hovered ? "#43a047" : "#4caf50"
                    radius: 3
                }
                
                onClicked: {
                    var selectedCodes = stockModel.getSelectedStockCodes();
                    uiClient.startStrategy(selectedCodes);
                }
            }
            
            Button {
                id: stopStrategyBtn
                text: "停止策略"
                width: 110
                height: 40
                Material.background: Material.Red
                Material.foreground: "white"
                
                // 添加按钮悬停效果
                hoverEnabled: true
                background: Rectangle {
                    id: stopStrategyBg
                    color: stopStrategyBtn.down ? "#c62828" : 
                           stopStrategyBtn.hovered ? "#e53935" : "#f44336"
                    radius: 3
                }
                
                onClicked: {
                    var selectedCodes = stockModel.getSelectedStockCodes();
                    uiClient.stopStrategy(selectedCodes);
                }
            }
            
            Button {
                id: cancelBtn
                text: "撤单"
                width: 80
                height: 40
                Material.background: Material.Orange
                Material.foreground: "white"
                
                // 添加按钮悬停效果
                hoverEnabled: true
                background: Rectangle {
                    id: cancelBg
                    color: cancelBtn.down ? "#ef6c00" : 
                           cancelBtn.hovered ? "#fb8c00" : "#ff9800"
                    radius: 3
                }
                
                onClicked: {
                    var selectedCodes = stockModel.getSelectedStockCodes();
                    uiClient.cancelOrder(selectedCodes);
                }
            }
            

            
            Button {
                id: addBtn
                text: "添加策略"
                width: 110
                height: 40
                Material.background: Material.Blue
                Material.foreground: "white"
                
                // 添加按钮悬停效果
                hoverEnabled: true
                background: Rectangle {
                    id: addBg
                    color: addBtn.down ? "#1565c0" : 
                           addBtn.hovered ? "#1976d2" : "#2196f3"
                    radius: 3
                }
                
                onClicked: {
                    addWindow.visible = true
                }
            }
            
            Button {
                id: deleteBtn
                text: "删除策略"
                width: 110
                height: 40
                Material.background: Material.Blue
                Material.foreground: "white"
                
                // 添加按钮悬停效果
                hoverEnabled: true
                background: Rectangle {
                    id: deleteBg
                    color: deleteBtn.down ? "#1565c0" : 
                           deleteBtn.hovered ? "#1976d2" : "#2196f3"
                    radius: 3
                }
                
                onClicked: {
                    var selectedCodes = stockModel.getSelectedStockCodes();
                    uiClient.deleteStrategy(selectedCodes);
                }
            }
            
            Button {
                id: logBtn
                text: "日志"
                width: 80
                height: 40
                Material.background: Material.Grey
                Material.foreground: "white"
                
                // 添加按钮悬停效果
                hoverEnabled: true
                background: Rectangle {
                    id: logBg
                    color: logBtn.down ? "#455a64" : 
                           logBtn.hovered ? "#546e7a" : "#607d8b"
                    radius: 3
                }
                
                onClicked: {
                    // 打开应用程序运行目录
                    uiClient.openLocalDirectory(appDir);
                }
            }
        }
    }
    
    // 加载交易策略详细设置窗口
    Loader {
        id: tsparamLoader
        source: "tsparam.qml"
    }
    
    // 提供对加载窗口的访问
    property alias addWindow: tsparamLoader.item

}