import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.Material 2.15
import QtQuick.Layouts 1.15
import QtQuick.Window 2.15
import QtQuick.LocalStorage 2.15
import QtQml.Models 2.15
import ConfigModel 1.0

// 交易策略详细设置窗口
Window {
    id: addWindow
    visible: false
    width: 900
    height: 700
    title: "交易策略详细设置"
    color: "#f5f5f5"
    flags: Qt.Window | Qt.WindowTitleHint | Qt.WindowCloseButtonHint
    
    // 配置模型属性
    property ConfigModel configModel: ConfigModel {}
    
    // 数据绑定
    Component.onCompleted: {
        if (configModel) {
            stockCodeInput.text = configModel.stockCode
            stockNameInput.text = configModel.stockName
            maxAmountInput.text = configModel.maxAmount
            maxTimesInput.text = configModel.maxTimes
            copyStrategyCheckbox.checked = configModel.copyStrategy
            boardStrategyCheckbox.checked = configModel.boardStrategy
            boardAmountField.text = configModel.boardAmount
            sweepStrategyCheckbox.checked = configModel.sweepStrategy
            sweepAmountField.text = configModel.sweepAmount
            cancelStrategyCheckbox.checked = configModel.cancelStrategy
            cancelAmountField.text = configModel.cancelAmount
            delayTimeField.text = configModel.delayTime
            condition1Checkbox.checked = configModel.condition1
            condition1TimeField.text = configModel.condition1Time
            condition1PercentField.text = configModel.condition1Percent
            condition2Checkbox.checked = configModel.condition2
            condition2AmountField.text = configModel.condition2Amount
            condition3Checkbox.checked = configModel.condition3
        }
    }
    
    Column {
        width: parent.width
        height: parent.height
        spacing: 20
        focus: true
        
        // 添加窗口关闭快捷键
        Keys.onEscapePressed: {
            addWindow.visible = false;
        }
        
        // 顶部股票信息
        Rectangle {
            width: parent.width
            height: 90
            color: "#e3f2fd"
            border.width: 1
            border.color: "#bbdefb"
            radius: 4
            
            Row {
                anchors.centerIn: parent
                spacing: 30
                
                // 证券代码组
                Column {
                    spacing: 5
                    
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "证券代码"
                        font.pointSize: 12
                        font.bold: true
                        color: "#1976d2"
                        width: 140
                        horizontalAlignment: Text.AlignHCenter
                    }
                    
                    TextField {
                        id: stockCodeInput
                        width: 120
                        placeholderText: "SH600234"
                        font.pointSize: 12
                        anchors.horizontalCenter: parent.horizontalCenter
                        // 添加焦点效果
                        background: Rectangle {
                            border.color: parent.activeFocus ? "#2196f3" : "#bdbdbd"
                            border.width: parent.activeFocus ? 2 : 1
                            radius: 3
                            color: "#ffffff"
                        }
                        // 当股票代码变化时，自动填充股票名称
                        onTextChanged: {
                            if (text.length > 0) {
                                var stockName = uiClient.getStockNameByCode(text);
                                if (stockName !== undefined && stockName !== "") {
                                    stockNameInput.text = stockName;
                                } else {
                                    stockNameInput.text = "";
                                }
                            } else {
                                stockNameInput.text = "";
                            }
                        }
                    }
                }
                
                // 证券名称组
                Column {
                    spacing: 5
                    
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "证券名称"
                        font.pointSize: 12
                        font.bold: true
                        color: "#1976d2"
                        width: 140
                        horizontalAlignment: Text.AlignHCenter
                    }
                    
                    TextField {
                        id: stockNameInput
                        width: 120
                        placeholderText: "科新发展"
                        font.pointSize: 12
                        anchors.horizontalCenter: parent.horizontalCenter
                        readOnly: true
                        // 添加焦点效果
                        background: Rectangle {
                            border.color: parent.activeFocus ? "#2196f3" : "#bdbdbd"
                            border.width: parent.activeFocus ? 2 : 1
                            radius: 3
                            color: "#ffffff"
                        }
                    }
                }
                
                // 单股票最大金额组
                Column {
                    spacing: 5
                    
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "单股票最大金额"
                        font.pointSize: 12
                        font.bold: true
                        color: "#1976d2"
                        width: 140
                        horizontalAlignment: Text.AlignHCenter
                    }
                    
                    Row {
                        anchors.horizontalCenter: parent.horizontalCenter
                        spacing: 5
                        
                        TextField {
                            id: maxAmountInput
                            width: 80
                            placeholderText: "100"
                            font.pointSize: 12
                            // 添加焦点效果
                            background: Rectangle {
                                border.color: parent.activeFocus ? "#2196f3" : "#bdbdbd"
                                border.width: parent.activeFocus ? 2 : 1
                                radius: 3
                                color: "#ffffff"
                            }
                            // 限制输入数字
                            validator: IntValidator { bottom: 0; top: 999999999 }
                        }
                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            text: "万元"
                            font.pointSize: 12
                            color: "#424242"
                        }
                    }
                }
                
                // 本股票单日买撤最大次数组
                Column {
                    spacing: 5
                    
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "本股票单日买撤最大次数"
                        font.pointSize: 12
                        font.bold: true
                        color: "#1976d2"
                        width: 140
                        horizontalAlignment: Text.AlignHCenter
                    }
                    
                    TextField {
                        id: maxTimesInput
                        width: 60
                        placeholderText: "20"
                        font.pointSize: 12
                        anchors.horizontalCenter: parent.horizontalCenter
                        // 添加焦点效果
                        background: Rectangle {
                            border.color: parent.activeFocus ? "#2196f3" : "#bdbdbd"
                            border.width: parent.activeFocus ? 2 : 1
                            radius: 3
                            color: "#ffffff"
                        }
                        // 限制输入数字
                        validator: IntValidator { bottom: 0; top: 9999 }
                    }
                }
            }
        }
        
        // 中间策略设置区域
        Row {
            width: parent.width
            height: 490
            spacing: 20
            
            // 左侧个股买入策略
            Rectangle {
                width: parent.width / 2 - 10
                height: parent.height
                color: "#ffffff"
                border.width: 1
                border.color: "#e0e0e0"
                radius: 4
                
                Column {
                    anchors.fill: parent
                    anchors.margins: 15
                    spacing: 15
                    
                    Text {
                        text: "个股买入策略"
                        font.pointSize: 16
                        font.bold: true
                        color: "#1976d2"
                    }
                    
                    // 复选框行
                    Row {
                        width: parent.width
                        spacing: 8
                        
                        CheckBox {
                            id: copyStrategyCheckbox
                            anchors.verticalCenter: parent.verticalCenter
                        }
                        
                        // 占位符，占据剩余空间，使文本靠右
                        Item {
                            width: parent.width - copyStrategyCheckbox.width - watchText.width - 16
                        }
                        
                        Text {
                            id: watchText
                            text: "盯盘前已封板不触发"
                            font.pointSize: 11
                            color: "#424242"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                    
                    // 排板策略
                    Rectangle {
                        width: parent.width
                        height: 70
                        color: "#f8f9fa"
                        border.width: 1
                        border.color: "#e0e0e0"
                        radius: 3
                        
                        Column {
                            anchors.fill: parent
                            anchors.margins: 8
                            spacing: 6
                            
                            Row {
                                spacing: 8
                                
                                CheckBox {
                                    id: boardStrategyCheckbox
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                Text {
                                    text: "排板策略"
                                    font.pointSize: 11
                                    font.bold: true
                                    color: "#1976d2"
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                            }
                            
                            Row {
                                spacing: 8
                                
                                // 使用空Item实现左侧缩进，值为CheckBox宽度加上间距，确保文本对齐
                                Item {
                                    width: boardStrategyCheckbox.width + 8
                                }
                                
                                // 移除原来的checkbox，因为已经移动到上面
                                Text {
                                    text: "封单金额大于等于"
                                    font.pointSize: 10
                                    color: "#424242"
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                TextField {
                                    id: boardAmountField
                                    width: 80
                                    placeholderText: "1000万"
                                    font.pointSize: 10
                                    anchors.verticalCenter: parent.verticalCenter
                                    // 添加焦点效果
                                    background: Rectangle {
                                        border.color: parent.activeFocus ? "#2196f3" : "#bdbdbd"
                                        border.width: parent.activeFocus ? 2 : 1
                                        radius: 2
                                        color: "#ffffff"
                                    }
                                    // 限制输入数字
                                    validator: IntValidator { bottom: 0; top: 999999999 }
                                }
                                Text {
                                    text: "元买入"
                                    font.pointSize: 10
                                    color: "#424242"
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                            }
                        }
                    }
                    
                    // 扫板策略
                    Rectangle {
                        width: parent.width
                        height: 70
                        color: "#f8f9fa"
                        border.width: 1
                        border.color: "#e0e0e0"
                        radius: 3
                        
                        Column {
                            anchors.fill: parent
                            anchors.margins: 8
                            spacing: 6
                            
                            Row {
                                spacing: 8
                                
                                CheckBox {
                                    id: sweepStrategyCheckbox
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                Text {
                                    text: "扫板策略"
                                    font.pointSize: 11
                                    font.bold: true
                                    color: "#1976d2"
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                            }
                            
                            Row {
                                spacing: 8
                                
                                // 使用空Item实现左侧缩进，值为CheckBox宽度加上间距，确保文本对齐
                                Item {
                                    width: sweepStrategyCheckbox.width + 8
                                }
                                
                                Text {
                                    text: "卖一价格涨停并且卖一价下于等于"
                                    font.pointSize: 10
                                    color: "#424242"
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                TextField {
                                    id: sweepAmountField
                                    width: 80
                                    placeholderText: "500万"
                                    font.pointSize: 10
                                    anchors.verticalCenter: parent.verticalCenter
                                    // 添加焦点效果
                                    background: Rectangle {
                                        border.color: parent.activeFocus ? "#2196f3" : "#bdbdbd"
                                        border.width: parent.activeFocus ? 2 : 1
                                        radius: 2
                                        color: "#ffffff"
                                    }
                                    // 限制输入数字
                                    validator: IntValidator { bottom: 0; top: 999999999 }
                                }
                                Text {
                                    text: "元买入"
                                    font.pointSize: 10
                                    color: "#424242"
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                            }
                        }
                    }
                    
                    // 撤买策略
                    Rectangle {
                        width: parent.width
                        height: 70
                        color: "#f8f9fa"
                        border.width: 1
                        border.color: "#e0e0e0"
                        radius: 3
                        
                        Column {
                            anchors.fill: parent
                            anchors.margins: 8
                            spacing: 6
                            
                            Row {
                                spacing: 8
                                
                                CheckBox {
                                    id: cancelStrategyCheckbox
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                Text {
                                    text: "撤买策略"
                                    font.pointSize: 11
                                    font.bold: true
                                    color: "#1976d2"
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                            }
                            
                            Row {
                                spacing: 8
                                
                                // 使用空Item实现左侧缩进，值为CheckBox宽度加上间距，增强子项与标题的视觉关联
                                Item {
                                    width: cancelStrategyCheckbox.width + 12
                                }
                                
                                Text {
                                    text: "未开板并且封单金额大于"
                                    font.pointSize: 10
                                    color: "#424242"
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                TextField {
                                    id: cancelAmountField
                                    width: 80
                                    placeholderText: "300万"
                                    font.pointSize: 10
                                    anchors.verticalCenter: parent.verticalCenter
                                    // 添加焦点效果
                                    background: Rectangle {
                                        border.color: parent.activeFocus ? "#2196f3" : "#bdbdbd"
                                        border.width: parent.activeFocus ? 2 : 1
                                        radius: 2
                                        color: "#ffffff"
                                    }
                                    // 限制输入数字
                                    validator: IntValidator { bottom: 0; top: 999999999 }
                                }
                                Text {
                                    text: "元买入"
                                    font.pointSize: 10
                                    color: "#424242"
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                            }
                        }
                    }
                }
            }
            
            // 右侧监控单策略
            Rectangle {
                width: parent.width / 2 - 10
                height: parent.height
                color: "#ffffff"
                border.width: 1
                border.color: "#e0e0e0"
                radius: 4
                
                Column {
                    anchors.fill: parent
                    anchors.margins: 15
                    spacing: 15
                    
                    Text {
                        text: "个股撤单策略"
                        font.pointSize: 16
                        font.bold: true
                        color: "#1976d2"
                    }
                    
                    // 延迟执行时间
                    Row {
                        spacing: 8
                        
                        TextField {
                            id: delayTimeField
                            width: 80
                            placeholderText: "200"
                            font.pointSize: 10
                            anchors.verticalCenter: parent.verticalCenter
                            // 添加焦点效果
                            background: Rectangle {
                                border.color: parent.activeFocus ? "#2196f3" : "#bdbdbd"
                                border.width: parent.activeFocus ? 2 : 1
                                radius: 2
                                color: "#ffffff"
                            }
                            // 限制输入数字
                            validator: IntValidator { bottom: 0; top: 999999 }
                        }
                        Text {
                            text: "ms后排板执行"
                            font.pointSize: 11
                            color: "#424242"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                    
                    // 条件1
                    Rectangle {
                        width: parent.width
                        height: 55
                        color: "#f8f9fa"
                        border.width: 1
                        border.color: "#e0e0e0"
                        radius: 3
                        
                        Row {
                            anchors.fill: parent
                            anchors.margins: 8
                            spacing: 6
                            
                            CheckBox {
                                id: condition1Checkbox
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            Text {
                                text: "条件1: "
                                font.pointSize: 10
                                color: "#424242"
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            TextField {
                                id: condition1TimeField
                                width: 70
                                placeholderText: "5000"
                                font.pointSize: 10
                                anchors.verticalCenter: parent.verticalCenter
                                // 添加焦点效果
                                background: Rectangle {
                                    border.color: parent.activeFocus ? "#2196f3" : "#bdbdbd"
                                    border.width: parent.activeFocus ? 2 : 1
                                    radius: 2
                                    color: "#ffffff"
                                }
                                // 限制输入数字
                                validator: IntValidator { bottom: 0; top: 99999 }
                            }
                            Text {
                                text: "毫秒内封单金额减少"
                                font.pointSize: 10
                                color: "#424242"
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            TextField {
                                id: condition1PercentField
                                width: 70
                                placeholderText: "25"
                                font.pointSize: 10
                                anchors.verticalCenter: parent.verticalCenter
                                // 添加焦点效果
                                background: Rectangle {
                                    border.color: parent.activeFocus ? "#2196f3" : "#bdbdbd"
                                    border.width: parent.activeFocus ? 2 : 1
                                    radius: 2
                                    color: "#ffffff"
                                }
                                // 限制输入数字
                                validator: IntValidator { bottom: 0; top: 100 }
                            }
                            Text {
                                text: "%"
                                font.pointSize: 10
                                color: "#424242"
                                anchors.verticalCenter: parent.verticalCenter
                            }
                        }
                    }
                    
                    // 条件2
                    Rectangle {
                        width: parent.width
                        height: 55
                        color: "#f8f9fa"
                        border.width: 1
                        border.color: "#e0e0e0"
                        radius: 3
                        
                        Row {
                            anchors.fill: parent
                            anchors.margins: 8
                            spacing: 6
                            
                            CheckBox {
                                id: condition2Checkbox
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            Text {
                                text: "条件2: 封单金额小于"
                                font.pointSize: 10
                                color: "#424242"
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            TextField {
                                id: condition2AmountField
                                width: 70
                                placeholderText: "500"
                                font.pointSize: 10
                                anchors.verticalCenter: parent.verticalCenter
                                // 添加焦点效果
                                background: Rectangle {
                                    border.color: parent.activeFocus ? "#2196f3" : "#bdbdbd"
                                    border.width: parent.activeFocus ? 2 : 1
                                    radius: 2
                                    color: "#ffffff"
                                }
                                // 限制输入数字
                                validator: IntValidator { bottom: 0; top: 100 }
                            }
                            Text {
                                text: "万元"
                                font.pointSize: 10
                                color: "#424242"
                                anchors.verticalCenter: parent.verticalCenter
                            }
                        }
                    }
                    
                    // 条件3
                    Rectangle {
                        width: parent.width
                        height: 55
                        color: "#f8f9fa"
                        border.width: 1
                        border.color: "#e0e0e0"
                        radius: 3
                        
                        Row {
                            anchors.fill: parent
                            anchors.margins: 8
                            spacing: 6
                            
                            CheckBox {
                                id: condition3Checkbox
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            Text {
                                text: "条件3: 允许部成撤买"
                                font.pointSize: 10
                                color: "#424242"
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            
                        }
                    }
                }
            }
        }
        
        // 底部按钮
        Row {
            anchors.right: parent.right
            anchors.rightMargin: 20
            spacing: 15
            
            Button {
                id: cancelEditBtn
                text: "放弃修改"
                width: 100
                height: 40
                Material.background: Material.Red
                Material.foreground: "white"
                
                // 添加按钮悬停效果
                hoverEnabled: true
                background: Rectangle {
                    id: cancelEditBg
                    color: cancelEditBtn.down ? "#c62828" : 
                           cancelEditBtn.hovered ? "#e53935" : "#f44336"
                    radius: 3
                }
                
                onClicked: {
                    // 关闭窗口
                    addWindow.visible = false;
                }
            }
            
            Button {
                id: saveBtn
                text: "保存并应用策略"
                width: 150
                height: 40
                Material.background: Material.Green
                Material.foreground: "white"
                
                // 添加按钮悬停效果
                hoverEnabled: true
                background: Rectangle {
                    id: saveBg
                    color: saveBtn.down ? "#2e7d32" : 
                           saveBtn.hovered ? "#43a047" : "#4caf50"
                    radius: 3
                }
                
                onClicked: {
                    // 将UI输入的值同步到configModel对象中
                    configModel.stockCode = stockCodeInput.text || "SH600234"
                    configModel.stockName = stockNameInput.text || "科新发展"
                    configModel.maxAmount = maxAmountInput.text || "100"
                    configModel.maxTimes = maxTimesInput.text || "20"
                    configModel.copyStrategy = copyStrategyCheckbox.checked
                    configModel.boardStrategy = boardStrategyCheckbox.checked
                    configModel.boardAmount = boardAmountField.text || "1000"
                    configModel.sweepStrategy = sweepStrategyCheckbox.checked
                    configModel.sweepAmount = sweepAmountField.text || "500"
                    configModel.cancelStrategy = cancelStrategyCheckbox.checked
                    configModel.cancelAmount = cancelAmountField.text || "300"
                    configModel.delayTime = delayTimeField.text || "200"
                    configModel.condition1 = condition1Checkbox.checked
                    configModel.condition1Time = condition1TimeField.text || "5000"
                    configModel.condition1Percent = condition1PercentField.text || "25"
                    configModel.condition2 = condition2Checkbox.checked
                    configModel.condition2Amount = condition2AmountField.text || "500"
                    configModel.condition3 = condition3Checkbox.checked
                    
                    // 调用CUIClient的saveAndApplyStrategy方法保存并应用策略，传递configModel对象
                    uiClient.saveAndApplyStrategy(configModel)
                    
                    // 关闭窗口
                    addWindow.visible = false
                }
            }
        }
    }
}