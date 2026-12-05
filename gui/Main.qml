import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

ApplicationWindow {
    id: root

    required property bool databaseConnected

    width: 1200
    height: 800

    minimumWidth: 900
    minimumHeight: 600

    visible: true
    title: "SIGCI - Sistema de Gestión de Inventarios"

    Material.theme: Material.Dark
    Material.primary: Material.Blue
    Material.accent: Material.Blue

    background: Rectangle {
        color: "#0F172A"
    }

    header: ToolBar {
        RowLayout {
            anchors.fill: parent

            Label {
                text: "SIGCI"
                font.pixelSize: 24
                font.bold: true

                Layout.leftMargin: 20
            }

            Item {
                Layout.fillWidth: true
            }

            Label {
                text: "v0.1.0"
                Layout.rightMargin: 20
            }
        }
    }

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 16

        Label {
            text: "SIGCI"
            font.pixelSize: 64
            font.bold: true
            color: "#60A5FA"

            Layout.alignment: Qt.AlignHCenter
        }

        Label {
            text: "Sistema de Gestión y Control de Inventarios"
            font.pixelSize: 22

            Layout.alignment: Qt.AlignHCenter
        }

        Label {
            text: "Tecnología de Objetos - UNSA"
            color: "#94A3B8"

            Layout.alignment: Qt.AlignHCenter
        }

        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            Layout.topMargin: 16

            width: 240
            height: 45
            radius: 8

            color: root.databaseConnected
                   ? "#14532D"
                   : "#7F1D1D"

            Label {
                anchors.centerIn: parent

                text: root.databaseConnected
                      ? "SQLite conectado"
                      : "SQLite desconectado"

                color: "white"
                font.bold: true
            }
        }
    }

    footer: ToolBar {
        Label {
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: parent.left
            anchors.leftMargin: 20

            text: "SIGCI | C++20 | Qt Quick | SQLite"
        }
    }
}
