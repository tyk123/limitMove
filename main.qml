import QtQuick 2.15
import QtQuick.Window 2.15

Window {
    id: window
    visible: true
    width: 1200
    height: 800
    title: "股票交易监控系统"
    
    // 加载主监控界面
    Loader {
        id: tswatchLoader
        source: "tswatch.qml"
        anchors.fill: parent
    }
}