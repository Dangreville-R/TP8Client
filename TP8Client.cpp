#include "TP8Client.h"

TP8Client::TP8Client(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    socket = new QTcpSocket(this);
}

void connectToHost(const QString& hostName, quint16 port);   


void TP8Client::onpushButtonConnexionClicked()
{
	QString ip = ui.lineEditIP->text();
	QString port = ui.lineEditPort->text();

    bool ok;
	int portAsInt = port.toInt(&ok);
    if (ok)
    {
		socket->connectToHost(ip, portAsInt);
    }
}

TP8Client::~TP8Client()
{}

    