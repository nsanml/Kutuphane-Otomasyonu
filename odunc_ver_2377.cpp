
#include "odunc_ver_2377.h"
#include "ui_odunc_ver_2377.h"
#include <QSqlError>

odunc_ver_2377::odunc_ver_2377(QSqlDatabase db,QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::odunc_ver_2377)
{
    ui->setupUi(this);
    QSqlQuery *sorgu = new QSqlQuery(db);
    listele();
    ui->uyeno->setEnabled(false);
    ui->kitapno->setEnabled(false);
    ui->dateEdit->setDate(QDate(2025, 5, 5));
}

odunc_ver_2377::~odunc_ver_2377()
{
    delete ui;
}

void odunc_ver_2377::listele()
{
    sorgu.prepare("select * from odunc_alinan");
    if(!sorgu.exec())
    {
        QPixmap ikonum(":/dosyalar/resim/kitap.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Ödünç alınma bilgisine ulaşırken sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    model1=new QSqlQueryModel();
    model1->setQuery(sorgu);
    ui->alinan->setModel(model1);

    sorgu.prepare("select * from odunc_teslim_edilen");
    if(!sorgu.exec())
    {
        QPixmap ikonum(":/dosyalar/resim/kitap.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Ödünç teslim bilgisine ulaşırken sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    model2=new QSqlQueryModel();
    model2->setQuery(sorgu);
    ui->teslim->setModel(model2);
}

void odunc_ver_2377::on_alinan_clicked(const QModelIndex &index)
{
    ui->uyeno->setText(model1->index(index.row(),0).data().toString());
    ui->kitapno->setText(model1->index(index.row(),1).data().toString());
}


void odunc_ver_2377::on_oduncver_clicked()
{
    QDate odunc_alinma_tarihi;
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
    sorgu.prepare("select odunc_alinan_tarih from odunc_alinan where uye_no = ? AND kitap_no = ?");
    sorgu.addBindValue(ui->uyeno->text());
    sorgu.addBindValue(ui->kitapno->text());

    if (!sorgu.exec() || !sorgu.next()) {
        QPixmap ikonum(":/dosyalar/resim/uyekayit.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Ödünç verme sırasında bir hata oluştu!");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }

    odunc_alinma_tarihi = QDate::fromString(sorgu.value(0).toString(), "dd-MM-yyyy");
    int fark = odunc_alinma_tarihi.daysTo(ui->dateEdit->date());

    if (fark < 0) {
        QPixmap ikonum(":/dosyalar/resim/uyekayit.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Teslim tarihi, ödünç alınma tarihinden önce olamaz.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    int borc = 0;
    if (fark > 15)
        borc = (fark - 15) * 4;

    sorgu.prepare("insert into odunc_teslim_edilen(uye_no, kitap_no, odunc_alinan_tarih, odunc_teslim_tarih, borc) values (?, ?, ?, ?, ?)");
    sorgu.addBindValue(ui->uyeno->text());
    sorgu.addBindValue(ui->kitapno->text());
    sorgu.addBindValue(odunc_alinma_tarihi.toString("dd-MM-yyyy"));
    sorgu.addBindValue(ui->dateEdit->date().toString("dd-MM-yyyy"));
    sorgu.addBindValue(borc);

    if (!sorgu.exec()) {
        QPixmap ikonum(":/dosyalar/resim/uyekayit.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Teslim kaydı oluşturulamadı!");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    sorgu.prepare("delete from odunc_alinan where uye_no = ? and kitap_no = ?");
    sorgu.addBindValue(ui->uyeno->text());
    sorgu.addBindValue(ui->kitapno->text());

    if (!sorgu.exec()) {
        QPixmap ikonum(":/dosyalar/resim/uyesil.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Ödünç alınan kayıt silinemedi!");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        sorgu.prepare("delete from odunc_teslim_edilen where uye_no=? and kitap_no=?");
        sorgu.addBindValue(ui->uyeno->text());
        sorgu.addBindValue(ui->kitapno->text());
        sorgu.exec();
        return;
    }

    //----------------------------------------------------------------
    int mevcut_sayi = 0;

    sorgu.prepare("select kitap_sayisi from kitap where kitap_no = ?");
    sorgu.addBindValue(ui->kitapno->text());

    if (sorgu.exec()) {
        if (sorgu.next()) {
            mevcut_sayi = sorgu.value(0).toInt();
        }
    }

    int yeni_sayi = mevcut_sayi + 1;

    QSqlQuery guncelle;
    guncelle.prepare("update kitap set kitap_sayisi = ? WHERE kitap_no = ?");
    guncelle.addBindValue(yeni_sayi);
    guncelle.addBindValue(ui->kitapno->text());

    if (!guncelle.exec()) {
        QPixmap ikonum(":/dosyalar/resim/kitap.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Kitap sayısı güncellenemedi!");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }

    listele();

}

