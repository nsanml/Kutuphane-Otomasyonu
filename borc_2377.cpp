
#include "borc_2377.h"
#include "ui_borc_2377.h"
#include <QSqlError>

borc_2377::borc_2377(QSqlDatabase db, QString uyeNo, QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::borc_2377),
    db(db), uyeNo(uyeNo)
{
    ui->setupUi(this);
    QSqlQuery *sorgu = new QSqlQuery(db);
    if (!db.open()) {
        ui->statusbar->showMessage("Veritabanına bağlanılamadı!");
    } else {
        ui->statusbar->showMessage("Veritabanına bağlanıldı.");
    }
    int kitap_no=NULL;
    listele();
}



borc_2377::~borc_2377()
{
    delete ui;
}

void borc_2377::listele()
{
    QSqlQuery sorgu(db);
    sorgu.prepare("select * from odunc_teslim_edilen where uye_no=?");
    sorgu.addBindValue(uyeNo.toInt());

    if (!sorgu.exec()) {
        QPixmap ikon(":/dosyalar/resim/borc_ode.png");
        QPixmap boyutluIkon = ikon.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Bilgiler alınırken hata oluştu!");
        msgBox.setIconPixmap(boyutluIkon);
        msgBox.exec();
        return;
    }
    model=new QSqlQueryModel();
    model->setQuery(sorgu);
    ui->odunc_teslim_table->setModel(model);
}

void borc_2377::on_odunc_teslim_table_clicked(const QModelIndex &index)
{
    ui->guncelborc->setText(model->index(index.row(), 4).data().toString());
    if(ui->guncelborc->text().toInt()==0)
    {
        QPixmap ikon(":/dosyalar/resim/borc_ode.png");
        QPixmap boyutluIkon = ikon.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        msgBox.setWindowTitle("");
        msgBox.setText("Borcunuz bulunmamaktadır!");
        msgBox.setIconPixmap(boyutluIkon);
        msgBox.exec();
        this->close();
    }
    uye_no=model->index(index.row(), 0).data().toInt();
    kitap_no=model->index(index.row(), 1).data().toInt();
}


void borc_2377::on_pushButton_clicked()
{
    if (ui->guncelborc->text().isEmpty() || ui->odemek->text().isEmpty())
    {
        QPixmap ikon(":/dosyalar/resim/bos.png");
        QPixmap boyutluIkon = ikon.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Boş alanları doldurunuz!");
        msgBox.setIconPixmap(boyutluIkon);
        msgBox.exec();
        return;
    }
    else
    {
        if (ui->odemek->text().toInt() > ui->guncelborc->text().toInt() || ui->odemek->text().toInt() < 0)
        {
            QPixmap ikon(":/dosyalar/resim/borc_ode.png");
            QPixmap boyutluIkon = ikon.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);

            msgBox.setWindowTitle("Uyarı");
            msgBox.setText("Geçerli bir ödeme miktarı giriniz!");
            msgBox.setIconPixmap(boyutluIkon);
            msgBox.exec();
            return;
        }
        int kalan=ui->guncelborc->text().toInt()-ui->odemek->text().toInt();
        sorgu.prepare("update odunc_teslim_edilen set borc=? where uye_no=? and kitap_no=?");
        sorgu.addBindValue(kalan);
        sorgu.addBindValue(uye_no);
        sorgu.addBindValue(kitap_no);
        if(!sorgu.exec())
        {
            QPixmap ikon(":/dosyalar/resim/borc_ode.png");
            QPixmap boyutluIkon = ikon.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);

            msgBox.setWindowTitle("Uyarı");
            msgBox.setText("Borç ödenirken bir hata oluştu!");
            msgBox.setIconPixmap(boyutluIkon);
            msgBox.exec();
            return;
        }
        else
        {
            QPixmap ikon(":/dosyalar/resim/borc_ode.png");
            QPixmap boyutluIkon = ikon.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);

            msgBox.setWindowTitle("Başarılı");
            msgBox.setText("Borcunuz ödendi.");
            msgBox.setIconPixmap(boyutluIkon);
            msgBox.exec();
        }
    }
    listele();
}

