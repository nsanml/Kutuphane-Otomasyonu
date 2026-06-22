
#include "odunc_al_2377.h"
#include "ui_odunc_al_2377.h"
#include <QSqlError>

odunc_al_2377::odunc_al_2377(QSqlDatabase db,QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::odunc_al_2377)
{
    ui->setupUi(this);
    QSqlQuery *sorgu = new QSqlQuery(db);
    listele();
    QMessageBox msgBox;
    ui->kitapno->setEnabled(false);
    ui->uyeno->setEnabled(false);
    ui->dateEdit->setDate(QDate(2025, 5, 5));
}

odunc_al_2377::~odunc_al_2377()
{
    delete ui;
}

void odunc_al_2377::listele()
{
    sorgu.prepare("select * from uye");
    if(!sorgu.exec())
    {
        QPixmap ikonum(":/dosyalar/resim/uyesorgu.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Üyelere ulaşırken sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    model1=new QSqlQueryModel();
    model1->setQuery(sorgu);
    ui->tumuye->setModel(model1);

    sorgu.prepare("select * from kitap");
    if(!sorgu.exec())
    {
        QPixmap ikonum(":/dosyalar/resim/kitap.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Üyelere ulaşırken sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    model2=new QSqlQueryModel();
    model2->setQuery(sorgu);
    ui->tumkitap->setModel(model2);

    sorgu.prepare("select * from odunc_alinan");
    if(!sorgu.exec())
    {
        QPixmap ikonum(":/dosyalar/resim/kitap.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Üyelere ulaşırken sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    model3=new QSqlQueryModel();
    model3->setQuery(sorgu);
    ui->alinan->setModel(model3);
}




void odunc_al_2377::on_tumuye_clicked(const QModelIndex &index)
{
    ui->uyeno->setText(model1->index(index.row(),0).data().toString());

}


void odunc_al_2377::on_tumkitap_clicked(const QModelIndex &index)
{
    ui->kitapno->setText(model2->index(index.row(),0).data().toString());
}

void odunc_al_2377::on_odunc_al_clicked()
{
    int sayac = 0;
    if(ui->uyeno->text().isEmpty() || ui->kitapno->text().isEmpty() )
    {
        QPixmap ikonum(":/dosyalar/resim/bos.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Girilmeyen bilgileri giriniz.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    sorgu.prepare("select count(*) from odunc_alinan where uye_no = ? and kitap_no = ?");
    sorgu.addBindValue(ui->uyeno->text());
    sorgu.addBindValue(ui->kitapno->text());

    if (sorgu.exec()) {
        while (sorgu.next()) {
            sayac = sorgu.value(0).toInt();
        }

        if (sayac > 0) {
            QPixmap ikonum(":/dosyalar/resim/oduncaldi.png");
            QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            msgBox.setWindowTitle("Uyarı");
            msgBox.setText("Bu üye bu kitabı zaten ödünç almıştır.");
            msgBox.setIconPixmap(boyutlu_ikonum);
            msgBox.exec();
            return;
        }
    }

    int mevcut_sayi = 0;

    sorgu.prepare("select kitap_sayisi from kitap where kitap_no = ?");
    sorgu.addBindValue(ui->kitapno->text());

    if (sorgu.exec()) {
        if (sorgu.next()) {
            mevcut_sayi = sorgu.value(0).toInt();
        }
    }
    if (mevcut_sayi > 0) {
        int yeni_sayi = mevcut_sayi - 1;

        QSqlQuery guncelle;
        guncelle.prepare("update kitap set kitap_sayisi = ? WHERE kitap_no = ?");
        guncelle.addBindValue(yeni_sayi);
        guncelle.addBindValue(ui->kitapno->text());

        if (!guncelle.exec()) {
            return;
        }
    } else {
        QPixmap ikonum(":/dosyalar/resim/kitapbitmis.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Bu kitap stokta kalmamış. Ödünç verilemez.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    QString formattedDate = ui->dateEdit->date().toString("dd-MM-yyyy");


    sorgu.prepare("insert into odunc_alinan(uye_no, kitap_no, odunc_alinan_tarih) values (?, ?, ?)");
    sorgu.addBindValue(ui->uyeno->text());
    sorgu.addBindValue(ui->kitapno->text());
    sorgu.addBindValue(formattedDate);

    if (!sorgu.exec()) {
        QPixmap ikonum(":/dosyalar/resim/oduncal.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Ödünç alma esnasında bir sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    listele();
}





