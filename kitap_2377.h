
#ifndef KITAP_2377_H
#define KITAP_2377_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QApplication>
#include <QMessageBox>
#include <QIcon>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QUrl>
#include <QPixmap>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkRequest>
#include <QDebug>
namespace Ui {
class kitap_2377;
}

class kitap_2377 : public QMainWindow
{
    Q_OBJECT

public:
    explicit kitap_2377(QSqlDatabase,QWidget *parent = nullptr);
    ~kitap_2377();
    void listele();

private slots:
    void on_kitaptablo_clicked(const QModelIndex &index);

    void on_kayit_clicked();

    void on_sil_clicked();

    void on_guncelle_clicked();
    void onBooksApiReply();
    void onImageDownloaded();

private:
    Ui::kitap_2377 *ui;
    QSqlQuery sorgu;
    QSqlQueryModel *kitap_model;
    QSqlQueryModel *alinan_model;
    QSqlQueryModel *verilen_model;
    QMessageBox msgBox;
    int sayac;
    QNetworkAccessManager *networkManager;
};

#endif // KITAP_2377_H
