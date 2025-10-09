#pragma once

#include <QtWidgets/QMainWindow>
#include "TP8Client.h"
#include "ui_TP8Client.h"
#include <QTcpSocket.h>

class TP8Client : public QMainWindow
{
    Q_OBJECT

public:
    TP8Client(QWidget *parent = nullptr);
    ~TP8Client();

private:
    Ui::TP8ClientClass ui;
    QTcpSocket* socket;

public slots:
    void SocketConnected();
	void onpushButtonDeconnexionClicked();
    void SocketDisconnected();
    void SocketReadyRead();
    void onButtonConnexionClicked();
	void onpushButtonDemandeClicked();
   // void onpushButtonDemande();
};

