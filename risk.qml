import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Window {
    id: riskWindow
    width: 1000
    height: 800
    visible: true
    title: "风控窗口"
    
    // 窗口标题栏
    Rectangle {
        width: parent.width
        height: 45
        color: "#ff9800"
        border.color: "#f57c00"
        border.width: 1
        
        Row {
            anchors.fill: parent
            spacing: 10
            
            Text {
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.leftMargin: 15
                text: "风控窗口"
                color: "white"
                font.pointSize: 16
                font.bold: true
            }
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
        
        Column {
            anchors.fill: parent
            spacing: 20
            anchors.margins: 10
            
            // 撤单次数面板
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
                        text: "撤单次数面板"
                        font.bold: true
                        font.pointSize: 14
                        color: "#ff9800"
                    }
                    
                    Text {
                        text: "正常风控中"
                        font.pointSize: 12
                        color: "#4caf50"
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.top: parent.top
                        anchors.topMargin: 20
                    }
                }
            }
            
            // 自成交面板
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
                        text: "自成交面板"
                        font.bold: true
                        font.pointSize: 14
                        color: "#ff9800"
                    }
                    
                    Text {
                        text: "正常风控中"
                        font.pointSize: 12
                        color: "#4caf50"
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.top: parent.top
                        anchors.topMargin: 20
                    }
                }
            }
            
            // 报撤单频率面板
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
                        text: "报撤单频率面板"
                        font.bold: true
                        font.pointSize: 14
                        color: "#ff9800"
                    }
                    
                    Text {
                        text: "正常风控中"
                        font.pointSize: 12
                        color: "#4caf50"
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.top: parent.top
                        anchors.topMargin: 20
                    }
                }
            }
        }
    }
}
