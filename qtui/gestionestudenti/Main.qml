pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic

ApplicationWindow {
    id: window
    required property var gestioneControllerService

    width: 860
    height: 620
    minimumWidth: 640
    minimumHeight: 500
    visible: true
    title: qsTr("Gestione studenti")
    color: window.pageColor

    property bool lightMode: Application.styleHints.colorScheme === Qt.Light
    property color pageColor: lightMode ? "#f1f5f9" : "#101722"
    property color panelColor: lightMode ? "#ffffff" : "#192331"
    property color cardColor: lightMode ? "#f7f9fc" : "#202c3b"
    property color inputColor: lightMode ? "#f8fafc" : "#111a25"
    property color textColor: lightMode ? "#17212e" : "#edf3fa"
    property color mutedTextColor: lightMode ? "#64748b" : "#a5b2c2"
    property color borderColor: lightMode ? "#dce4ed" : "#2c3949"
    property color accentColor: lightMode ? "#087f70" : "#59c3a5"
    property color accentHoverColor: lightMode ? "#06695e" : "#47ad92"
    property color errorColor: lightMode ? "#b42318" : "#ff8e86"
    property string matricolaSelezionata: ""
    property string nomeStudenteSelezionato: ""

    GridLayout {
        id: grid
        columns: width < 400 ? 1 : 2
        rowSpacing: 16
        columnSpacing: 16
        anchors.fill: parent
        anchors.margins: 20

        Rectangle {
            id: rectangle1
            color: window.panelColor
            radius: 16
            border.color: window.borderColor
            border.width: 1
            Layout.fillHeight: true
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 12
                Label{
                    text: "Gestione studenti"
                    color: window.textColor
                    font.pixelSize: 21
                    font.weight: Font.DemiBold
                    Layout.fillWidth: true
                }
                Label {
                    text: "Panoramica e inserimento"
                    color: window.mutedTextColor
                    font.pixelSize: 12
                    Layout.fillWidth: true
                }
                RowLayout{
                    spacing: 10
                    Layout.fillWidth: true
                    Rectangle{
                        color: window.cardColor
                        radius: 12
                        border.color: window.borderColor
                        border.width: 1
                        Layout.fillWidth: true
                        Layout.preferredHeight: 76
                        RowLayout{
                            anchors.fill: parent
                            anchors.margins: 12
                            Label{
                                text: "Studenti"
                                color: window.mutedTextColor
                                font.pixelSize: 11
                            }
                            Label{
                                text: window.gestioneControllerService.numeroStudenti
                                color: window.textColor
                                font.pixelSize: 20
                                font.weight: Font.DemiBold
                            }
                        }
                    }
                    Rectangle{
                        color: window.cardColor
                        radius: 12
                        border.color: window.borderColor
                        border.width: 1
                        Layout.fillWidth: true
                        Layout.preferredHeight: 76
                        RowLayout{
                            anchors.fill: parent
                            anchors.margins: 12
                            Label{
                                text: "Media"
                                color: window.mutedTextColor
                                font.pixelSize: 11
                            }
                            Label{
                                text: window.gestioneControllerService.mediaComplessiva
                                color: window.textColor
                                font.pixelSize: 20
                                font.weight: Font.DemiBold
                            }
                        }
                    }
                }

                Label{
                    Layout.topMargin: 16
                    text: "Nuovo studente"
                    color: window.textColor
                    font.pixelSize: 15
                    font.weight: Font.DemiBold
                }
                TextField{
                    id: nomeField
                    Layout.fillWidth: true;
                    implicitHeight: 44
                    placeholderText: "Nome"
                    leftPadding: 12
                    color: window.textColor
                    placeholderTextColor: window.mutedTextColor
                    background: Rectangle {
                        radius: 9
                        color: window.inputColor
                        border.color: nomeField.activeFocus
                                      ? window.accentColor : window.borderColor
                        border.width: nomeField.activeFocus ? 2 : 1
                    }
                }
                TextField{
                    id: cognomeField
                    Layout.fillWidth: true;
                    implicitHeight: 44
                    placeholderText: "Cognome"
                    leftPadding: 12
                    color: window.textColor
                    placeholderTextColor: window.mutedTextColor
                    background: Rectangle {
                        radius: 9
                        color: window.inputColor
                        border.color: cognomeField.activeFocus
                                      ? window.accentColor : window.borderColor
                        border.width: cognomeField.activeFocus ? 2 : 1
                    }
                }
                TextField{
                    id: matricolaField
                    Layout.fillWidth: true;
                    implicitHeight: 44
                    placeholderText: "Matricola (max 12 caratteri)"
                    maximumLength: 12
                    leftPadding: 12
                    color: window.textColor
                    placeholderTextColor: window.mutedTextColor
                    background: Rectangle {
                        radius: 9
                        color: window.inputColor
                        border.color: matricolaField.activeFocus
                                      ? window.accentColor : window.borderColor
                        border.width: matricolaField.activeFocus ? 2 : 1
                    }
                }
                TextField{
                    id: votiField
                    Layout.fillWidth: true;
                    implicitHeight: 44
                    placeholderText: "Voti iniziali, separati da virgola"
                    leftPadding: 12
                    color: window.textColor
                    placeholderTextColor: window.mutedTextColor
                    background: Rectangle {
                        radius: 9
                        color: window.inputColor
                        border.color: votiField.activeFocus
                                      ? window.accentColor : window.borderColor
                        border.width: votiField.activeFocus ? 2 : 1
                    }
                }
                Button{
                    id: aggiungiButton
                    text: "Aggiungi studente"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 44
                    contentItem: Label {
                        text: "Aggiungi studente"
                        color: "#ffffff"
                        font.pixelSize: 13
                        font.weight: Font.DemiBold
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                    background: Rectangle {
                        radius: 9
                        color: aggiungiButton.down
                               ? window.accentHoverColor : window.accentColor
                    }
                    onClicked: {
                        const errore = window.gestioneControllerService.aggiungiStudente(
                            nomeField.text,
                            cognomeField.text,
                            matricolaField.text,
                            votiField.text
                        )

                        feedbackLabel.text = errore === ""
                            ? "Studente inserito"
                            : errore
                        feedbackLabel.color = errore === ""
                            ? window.accentColor
                            : window.errorColor
                    }
                }
                Label{
                    id: feedbackLabel
                    color: window.mutedTextColor
                    font.pixelSize: 11
                    visible: text.length > 0
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                }
                Label{
                    Layout.fillHeight: true;
                }
            }
        }

        Rectangle {
            id: rectangle2
            color: window.panelColor
            radius: 16
            border.color: window.borderColor
            border.width: 1
            Layout.fillHeight: true
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 12
                Label{
                    text: "Studenti"
                    color: window.textColor
                    font.pixelSize: 21
                    font.weight: Font.DemiBold
                    Layout.fillWidth: true
                }

                Label {
                    text: "Cerca per matricola e seleziona una persona per aggiungere un voto."
                    color: window.mutedTextColor
                    font.pixelSize: 12
                    wrapMode: Text.WordWrap
                    Layout.fillWidth: true
                }

                TextField{
                    id: searchField
                    Layout.fillWidth: true
                    implicitHeight: 44
                    placeholderText: "Cerca per matricola"
                    leftPadding: 12
                    color: window.textColor
                    placeholderTextColor: window.mutedTextColor
                    background: Rectangle {
                        radius: 9
                        color: window.inputColor
                        border.color: searchField.activeFocus
                                      ? window.accentColor : window.borderColor
                        border.width: searchField.activeFocus ? 2 : 1
                    }
                }

                ListView {
                    id: studentList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    spacing: 9

                    ScrollBar.vertical: ScrollBar {
                        id: studentVerticalScrollBar
                        visible: studentList.count > 0
                                 && studentList.contentHeight > studentList.height
                        policy: ScrollBar.AlwaysOn
                        width: 10

                        background: Rectangle {
                            color: window.cardColor
                            radius: width / 2
                        }

                        contentItem: Rectangle {
                            color: window.mutedTextColor
                            radius: width / 2
                        }
                    }

                    model: {
                        const tuttiGliStudenti =
                            window.gestioneControllerService.studenti
                        const matricola = searchField.text.trim()

                        if (matricola.length === 0)
                            return tuttiGliStudenti

                        return window.gestioneControllerService.cercaStudenti(matricola)
                    }

                    delegate: Rectangle {
                        id: studentDelegate
                        required property var modelData

                        width: studentList.width
                               - (studentVerticalScrollBar.visible
                                  ? studentVerticalScrollBar.width + 8 : 0)
                        height: 76
                        radius: 11
                        color: studentDelegateMouse.containsMouse
                               ? (window.lightMode ? "#e8f4f1" : "#29394b")
                               : window.cardColor
                        border.color: studentDelegateMouse.containsMouse
                                      ? window.accentColor : window.borderColor
                        border.width: 1

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 11
                            spacing: 11

                            Rectangle {
                                Layout.preferredWidth: 42
                                Layout.preferredHeight: 42
                                radius: 21
                                color: window.lightMode ? "#d9eee8" : "#24473f"

                                Label {
                                    anchors.centerIn: parent
                                    text: studentDelegate.modelData.nome.substring(0, 1).toUpperCase()
                                          + studentDelegate.modelData.cognome.substring(0, 1).toUpperCase()
                                    color: window.accentColor
                                    font.pixelSize: 14
                                    font.weight: Font.DemiBold
                                }
                            }

                            ColumnLayout {
                                spacing: 4
                                Layout.fillWidth: true

                                Label {
                                    text: studentDelegate.modelData.nome + " "
                                          + studentDelegate.modelData.cognome
                                    color: window.textColor
                                    font.pixelSize: 13
                                    font.weight: Font.DemiBold
                                    elide: Text.ElideRight
                                    Layout.fillWidth: true
                                }

                                Label {
                                    text: "Matricola " + studentDelegate.modelData.matricola
                                          + "   ·   Media "
                                          + Number(studentDelegate.modelData.media).toFixed(2)
                                    color: window.mutedTextColor
                                    font.pixelSize: 11
                                    elide: Text.ElideRight
                                    Layout.fillWidth: true
                                }
                            }
                        }

                        MouseArea {
                            id: studentDelegateMouse
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            hoverEnabled: true
                            onClicked: {
                                window.matricolaSelezionata =
                                    studentDelegate.modelData.matricola
                                window.nomeStudenteSelezionato =
                                    studentDelegate.modelData.nome + " "
                                    + studentDelegate.modelData.cognome
                                votoField.clear()
                                votoErrore.text = ""
                                votoDialog.open()
                            }
                        }
                    }
                }
            }
        }
    }

    Dialog {
        id: votoDialog
        x: (window.width - width) / 2
        y: (window.height - height) / 2
        width: 360
        padding: 20
        modal: true
        title: "Aggiungi un voto"

        background: Rectangle {
            color: window.panelColor
            radius: 15
            border.color: window.borderColor
            border.width: 1
        }

        contentItem: ColumnLayout {
            spacing: 10

            Label {
                text: "Studente"
                color: window.mutedTextColor
                font.pixelSize: 11
                font.weight: Font.DemiBold
                Layout.fillWidth: true
            }

            Label {
                text: window.nomeStudenteSelezionato
                color: window.textColor
                font.pixelSize: 15
                font.weight: Font.DemiBold
                Layout.fillWidth: true
            }

            TextField {
                id: votoField
                Layout.fillWidth: true
                implicitHeight: 46
                leftPadding: 12
                placeholderText: "Inserisci un voto da 18 a 32"
                color: window.textColor
                placeholderTextColor: window.mutedTextColor
                background: Rectangle {
                    radius: 9
                    color: window.inputColor
                    border.color: votoField.activeFocus
                                  ? window.accentColor : window.borderColor
                    border.width: votoField.activeFocus ? 2 : 1
                }
                validator: IntValidator {
                    bottom: 18
                    top: 32
                }
            }

            Label {
                id: votoErrore
                Layout.fillWidth: true
                color: window.errorColor
                font.pixelSize: 11
                wrapMode: Text.Wrap
                visible: text.length > 0
            }
        }

        footer: RowLayout {
            spacing: 10

            Button {
                id: annullaButton
                text: "Annulla"
                Layout.fillWidth: true
                Layout.preferredHeight: 42
                contentItem: Label {
                    text: "Annulla"
                    color: window.textColor
                    font.pixelSize: 12
                    font.weight: Font.DemiBold
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    radius: 9
                    color: annullaButton.down ? window.borderColor : window.cardColor
                    border.color: window.borderColor
                    border.width: 1
                }
                onClicked: votoDialog.close()
            }

            Button {
                id: salvaButton
                text: "Salva"
                enabled: votoField.acceptableInput
                Layout.fillWidth: true
                Layout.preferredHeight: 42
                contentItem: Label {
                    text: "Salva voto"
                    color: "#ffffff"
                    font.pixelSize: 12
                    font.weight: Font.DemiBold
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    radius: 9
                    color: !salvaButton.enabled
                           ? window.mutedTextColor
                           : (salvaButton.down
                              ? window.accentHoverColor : window.accentColor)
                }
                onClicked: {
                    const errore = window.gestioneControllerService.aggiungiVoto(
                        window.matricolaSelezionata,
                        Number(votoField.text)
                    )

                    if (errore === "") {
                        votoDialog.close()
                    } else {
                        votoErrore.text = errore
                    }
                }
            }
        }
    }
}
