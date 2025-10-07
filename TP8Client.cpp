#include "TP8Client.h"

TP8Client::TP8Client(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    socket = new QTcpSocket(this);
	QObject::connect(socket, SIGNAL(connected()), this, SLOT(SocketConnected()));
}
 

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

void TP8Client::SocketConnected()
{
    ui.labelEtatConnexion->setText("Connecté");
}

void TP8Client::onpushButtonDegreClicked()
{

}

void TP8Client::onpushButtonFarenheitClicked()
{

}

void TP8Client::onpushButtonHumiditeClicked()
{

}


TP8Client::~TP8Client()
{}

    