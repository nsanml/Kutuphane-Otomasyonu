
#include "giris_2377.h"
#include "ui_giris_2377.h"
#include "main_2377.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QPixmap>
#include <QMessageBox>

giris_2377::giris_2377(QSqlDatabase db, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::giris_2377)
{
    ui->setupUi(this);
    QSqlQuery *sorgu = new QSqlQuery(db);
    if (!db.open()) {
            ui->statusbar->showMessage("Veritabanı baplanılamadı!");
        } else {
            ui->statusbar->showMessage("Veritabanına bağlanıldı.");
        }

}

giris_2377::~giris_2377()
{
    delete ui;
}

void giris_2377::showHataMesaji(const QString &mesaj)
{
    QPixmap ikon(":/dosyalar/resim/basarisiz.png");
    QPixmap boyutluIkon = ikon.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    msgBox.setWindowTitle("Uyarı");
    msgBox.setText(mesaj);
    msgBox.setIconPixmap(boyutluIkon);
    msgBox.exec();
}

void giris_2377::on_pushButton_clicked()
{
    QString girilenTc = ui->lineEdit_2->text().trimmed();
    QString girilenSifre = ui->lineEdit->text().trimmed();

    if (girilenTc.isEmpty() || girilenSifre.isEmpty()) {
        QPixmap ikon(":/dosyalar/resim/bos.png");
        QPixmap boyutluIkon = ikon.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Alanları lütfen doldurunuz.");
        msgBox.setIconPixmap(boyutluIkon);
        msgBox.exec();
        return;
    }

    sorgu.prepare("SELECT * FROM gorevliler WHERE gorevli_tc = :tc AND gorevli_sifre = :sifre");
    sorgu.bindValue(":tc", girilenTc);
    sorgu.bindValue(":sifre", girilenSifre);

    if (!sorgu.exec()) {
        qDebug() << "Sorgu çalıştırılamadı:" << sorgu.lastError().text();
        showHataMesaji("Veritabanı hatası oluştu!");
        return;
    }

    if (sorgu.next()) {
        QString dbTc = sorgu.value("gorevli_tc").toString().trimmed();
        QString dbSifre = sorgu.value("gorevli_sifre").toString().trimmed();

        if (dbTc == girilenTc && dbSifre == girilenSifre) {
            emit girisBasarili();
            this->close();
        } else {
            showHataMesaji("T.C.K.N. ya da şifreniz hatalı!");
        }
    } else {
        showHataMesaji("T.C.K.N. ya da şifreniz hatalı!");
    }
}

void giris_2377::on_pushButton_2_clicked()
{
    sorgu.prepare("insert into gorevliler(gorevli_tc, gorevli_sifre) values(?,?)");
    sorgu.addBindValue(ui->lineEdit_2->text());
    sorgu.addBindValue(ui->lineEdit->text());
    if (!sorgu.exec())
    {
        showHataMesaji("Kayıt sırasında hata oluştu!");
    }
    else
    {
        QPixmap ikon(":/dosyalar/resim/uyekayit.png");
        QPixmap boyutluIkon = ikon.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        msgBox.setWindowTitle("Başarılı");
        msgBox.setText("Kaydınız başarıyla oluşturulmuştur.");
        msgBox.setIconPixmap(boyutluIkon);
        msgBox.exec();
    }
    ui->lineEdit->clear();
    ui->lineEdit_2->clear();
}

