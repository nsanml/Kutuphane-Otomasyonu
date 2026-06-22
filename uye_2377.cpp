
#include "uye_2377.h"
#include "ui_uye_2377.h"
#include "borc_2377.h"

uye_2377::uye_2377(QSqlDatabase _db, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::uye_2377), db(_db)
{
    ui->setupUi(this);
    QSqlQuery *sorgu = new QSqlQuery(db);
    listele();
    QMessageBox msgBox;
    ui->no_edit->setEnabled(false);
}

uye_2377::~uye_2377()
{
    delete ui;
}

void uye_2377::listele()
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
    model=new QSqlQueryModel();
    model->setQuery(sorgu);
    ui->uye_table->setModel(model);
}


void uye_2377::on_uye_table_clicked(const QModelIndex &index)
{
    ui->no_edit->setText(model->index(index.row(),0).data().toString());
    ui->ad_edit->setText(model->index(index.row(),1).data().toString());
    ui->soyad_edit->setText(model->index(index.row(),2).data().toString());
}


void uye_2377::on_kayit_clicked()
{
    if(ui->ad_edit->text().isEmpty() || ui->soyad_edit->text().isEmpty())
    {
        QPixmap ikonum(":/dosyalar/resim/bos.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Girilmeyen bilgileri giriniz.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    sorgu.prepare("insert into uye(uye_ad,uye_soyad) values(?,?)");
    sorgu.addBindValue(ui->ad_edit->text());
    sorgu.addBindValue(ui->soyad_edit->text());
    if(!sorgu.exec())
    {
        QPixmap ikonum(":/dosyalar/resim/uyekayit.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Kayıt esnasında bir sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    listele();
    ui->ad_edit->clear();
    ui->soyad_edit->clear();
    ui->no_edit->clear();
}


void uye_2377::on_sil_clicked()
{
    int sayac=0,kontrol=0;
    sorgu.prepare("select count(*) from odunc_alinan where uye_no=?");
    sorgu.addBindValue(ui->no_edit->text());
    if (sorgu.exec()) {
        while(sorgu.next()) {
            sayac = sorgu.value(0).toInt();
        }
        if (sayac > 0) {
            sorgu.prepare("select count(*) from odunc_teslim_edilen where uye_no=?");
            sorgu.addBindValue(ui->no_edit->text());
            if(sorgu.exec())
                {
                    while(sorgu.next())
                    {
                        kontrol=sorgu.value(0).toInt();
                    }
                    if(kontrol!=sayac)
                    {
                        QPixmap ikonum(":/dosyalar/resim/uyesil.png");
                        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                        msgBox.setWindowTitle("Uyarı");
                        msgBox.setText("Bu üye silinemez! Teslim etmediği kitaplar vardır.");
                        msgBox.setIconPixmap(boyutlu_ikonum);
                        msgBox.exec();
                        return;
                    }
                }
            }
        sorgu.prepare("delete from uye where uye_no=?");
        sorgu.addBindValue(ui->no_edit->text());
        if(!sorgu.exec()){
            QPixmap ikonum(":/dosyalar/resim/uyesil.png");
            QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            msgBox.setWindowTitle("Uyarı");
            msgBox.setText("Silme esnasında bir sorun oluştu!");
            msgBox.setIconPixmap(boyutlu_ikonum);
            msgBox.exec();
            return;
        }
        listele();
        }
    ui->ad_edit->clear();
    ui->no_edit->clear();
    ui->soyad_edit->clear();
}



void uye_2377::on_pushButton_clicked()
{
    sorgu.prepare("update uye set uye_ad=?, uye_soyad=? where uye_no=?");
    sorgu.addBindValue(ui->ad_edit->text());
    sorgu.addBindValue(ui->soyad_edit->text());
    sorgu.addBindValue(ui->no_edit->text());
    if(!sorgu.exec())
    {
        QPixmap ikonum(":/dosyalar/resim/uyeguncelleme.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Güncelleme esnasında bir sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    listele();
    ui->no_edit->clear();
    ui->ad_edit->clear();
    ui->soyad_edit->clear();
}

void uye_2377::on_borc_clicked()
{
    QString uyeNo = ui->no_edit->text();
    borc_2377 *borc = new borc_2377(db, uyeNo, this);
    borc->show();
}

