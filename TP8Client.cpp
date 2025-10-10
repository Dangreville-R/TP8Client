#include "TP8Client.h"
#include <iostream>
#include <QtCore>
#include <QtGUI>

TP8Client::TP8Client(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    ui.lineEditIP->setText("127.0.0.1");
    ui.lineEditPort->setText("1234");
    socket = new QTcpSocket(this);
	QObject::connect(socket, SIGNAL(connected()), this, SLOT(SocketConnected())); // connecté
    QObject::connect(socket, SIGNAL(disconnected()), this, SLOT(SocketDisconnected())); // déconnecté
    QObject::connect(socket, SIGNAL(readyRead()), this, SLOT(SocketReadyRead())); // read réponse
    QObject::connect(socket, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(SocketError(QAbstractSocket::SocketError)));
}
 

void TP8Client::onButtonConnexionClicked()
{
	std::cout << "Connexion..." << std::endl;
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
    ui.labelEtatConnexion->setText("Connecte");
}

void TP8Client::onpushButtonDemandeClicked()
{
    QString demande = ui.lineEditDemande->text();
    if (socket->state() == QTcpSocket::ConnectedState)
    {
        socket->write(demande.toStdString().c_str());
        //socket->read();
    }
    else {
		ui.labelEtatConnexion->setText("Pas connecte au serveur");
    }

}

void TP8Client::onpushButtonDeconnexionClicked()
{
	if (socket->state() == QTcpSocket::ConnectedState)
	{
		socket->disconnectFromHost();
	}
}

void TP8Client::SocketDisconnected()
{
	ui.labelEtatConnexion->setText("Deconnecte");
}

void TP8Client::SocketReadyRead()
{
	QByteArray data = socket->readAll();
	QString response = QString::fromStdString(data.toStdString());
	ui.labelReponse->setText(response);
}

void TP8Client::SocketError(QAbstractSocket::SocketError error)
{
    ui.labelEtatConnexion->setText("Erreur de connexion : " + socket->errorString());
}






//void TP8Client::onpushButtonHumiditeClicked()
//{
//
//}


TP8Client::~TP8Client()
{}