
#include "kitap_2377.h"
#include "ui_kitap_2377.h"
#include <QSqlError>
kitap_2377::kitap_2377(QSqlDatabase db,QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::kitap_2377)
{

    ui->setupUi(this);
    QSqlQuery *sorgu = new QSqlQuery(db);
    networkManager = new QNetworkAccessManager(this);
    listele();
    QMessageBox msgBox;
    ui->kitapno_edit->setEnabled(false);
}

kitap_2377::~kitap_2377()
{
    delete ui;
}

void kitap_2377::listele()
{
    sorgu.prepare("select * from kitap");
    if(!sorgu.exec())
    {
        QPixmap ikonum(":/dosyalar/resim/uyekayit.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Kayıt sorgusunda sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    kitap_model=new QSqlQueryModel();
    kitap_model->setQuery(sorgu);
    ui->kitaptablo->setModel(kitap_model);
}


void kitap_2377::on_kitaptablo_clicked(const QModelIndex &index)
{
    ui->kitapno_edit->setText(kitap_model->index(index.row(),0).data().toString());
    ui->kitapad_edit->setText(kitap_model->index(index.row(),1).data().toString());
    ui->yazar_edit->setText(kitap_model->index(index.row(),2).data().toString());
    ui->stoksay_edit->setText(kitap_model->index(index.row(),3).data().toString());

    sorgu.prepare("select * from odunc_alinan where kitap_no=?");
    sorgu.addBindValue(ui->kitapno_edit->text());
    if(!sorgu.exec())
    {
        QPixmap ikonum(":/dosyalar/resim/uyekayit.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Kayıt sorgusunda sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    alinan_model=new QSqlQueryModel();
    alinan_model->setQuery(sorgu);
    ui->alinantablo->setModel(alinan_model);

    sorgu.prepare("select * from odunc_teslim_edilen where kitap_no=?");
    sorgu.addBindValue(ui->kitapno_edit->text());
    if(!sorgu.exec())
    {
        QPixmap ikonum(":/dosyalar/resim/uyekayit.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Kayıt sorgusunda sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    verilen_model=new QSqlQueryModel();
    verilen_model->setQuery(sorgu);
    ui->verilentablo->setModel(verilen_model);
    //-------------------------------------------------------------------------
    QString kitap_adi = ui->kitapad_edit->text().trimmed();
    QString yazar_adi = ui->yazar_edit->text().trimmed();

    if (kitap_adi.isEmpty() && yazar_adi.isEmpty()) return;

    // API sorgusunu oluştur
    QString query;

    if (!kitap_adi.isEmpty())
        query += "intitle:" + kitap_adi;

    if (!yazar_adi.isEmpty()) {
        if (!query.isEmpty())
            query += "+";
        query += "inauthor:" + yazar_adi;
    }

    QString apiUrl = "https://www.googleapis.com/books/v1/volumes?q=" + QUrl::toPercentEncoding(query);
    QUrl url(apiUrl);
    QNetworkRequest request(url);
    qDebug() << "API URL:" << apiUrl;

    QNetworkReply* reply = networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, &kitap_2377::onBooksApiReply);

}



void kitap_2377::on_kayit_clicked()
{
    if(ui->kitapad_edit->text().isEmpty() || ui->yazar_edit->text().isEmpty() || ui->stoksay_edit->text().isEmpty())
    {
        QPixmap ikonum(":/dosyalar/resim/bos.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Girilmeyen bilgileri giriniz.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    int sayac=0;
    sorgu.prepare("select * from kitap where kitap_ad=? and kitap_yazar=?");
    sorgu.addBindValue(ui->kitapad_edit->text());
    sorgu.addBindValue(ui->yazar_edit->text());
    if(sorgu.exec())
    {
        while(sorgu.next())
        {
            sayac = sorgu.value(0).toInt();
        }

        if (sayac > 0) {
            QPixmap ikonum(":/dosyalar/resim/kitap.png");
            QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            msgBox.setWindowTitle("Uyarı");
            msgBox.setText("Bu kitap sistemde zaten kayıtlı!");
            msgBox.setIconPixmap(boyutlu_ikonum);
            msgBox.exec();
            return;
        }
    }
    sorgu.prepare("insert into kitap(kitap_ad,kitap_yazar,kitap_sayisi) values(?,?,?)");
    sorgu.addBindValue(ui->kitapad_edit->text());
    sorgu.addBindValue(ui->yazar_edit->text());
    sorgu.addBindValue(ui->stoksay_edit->text());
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
    ui->kitapad_edit->clear();
    ui->kitapno_edit->clear();
    ui->yazar_edit->clear();
    ui->stoksay_edit->clear();
}


void kitap_2377::on_sil_clicked()
{
    int sayac=0,kontrol=0;
    sorgu.prepare("select count(*) from odunc_alinan where kitap_no=?");
    sorgu.addBindValue(ui->kitapno_edit->text());
    if (sorgu.exec()) {
        sayac=0;
        while(sorgu.next()) {
            sayac = sorgu.value(0).toInt();
        }
        if (sayac > 0) {
            sorgu.prepare("select count(*) from odunc_teslim_edilen where kitap_no=?");
            sorgu.addBindValue(ui->kitapno_edit->text());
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
                        msgBox.setText("Bu kitap silinemez! Bir üyeye ödünç verilmiştir.");
                        msgBox.setIconPixmap(boyutlu_ikonum);
                        msgBox.exec();
                        return;
                    }
                }
            }
        }
    sorgu.prepare("delete from kitap where kitap_no=?");
    sorgu.addBindValue(ui->kitapno_edit->text());
    if(!sorgu.exec()){
        QPixmap ikonum(":/dosyalar/resim/kitap.png");
        QPixmap boyutlu_ikonum = ikonum.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        msgBox.setWindowTitle("Uyarı");
        msgBox.setText("Silme esnasında bir sorun oluştu!");
        msgBox.setInformativeText("Lütfen daha sonra tekrar deneyin.");
        msgBox.setIconPixmap(boyutlu_ikonum);
        msgBox.exec();
        return;
    }
    listele();
    ui->kitapad_edit->clear();
    ui->kitapno_edit->clear();
    ui->yazar_edit->clear();
    ui->stoksay_edit->clear();
    }



void kitap_2377::on_guncelle_clicked()
{
    sorgu.prepare("update kitap set kitap_ad=?, kitap_yazar=?, kitap_sayisi=? where kitap_no=?");
    sorgu.addBindValue(ui->kitapad_edit->text());
    sorgu.addBindValue(ui->yazar_edit->text());
    sorgu.addBindValue(ui->stoksay_edit->text());
    sorgu.addBindValue(ui->kitapno_edit->text());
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
    ui->kitapad_edit->clear();
    ui->kitapno_edit->clear();
    ui->yazar_edit->clear();
    ui->stoksay_edit->clear();
}
void kitap_2377::onBooksApiReply()
{
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    if (reply->error() != QNetworkReply::NoError) {
        ui->resim->setText("Kitap API hatası: " + reply->errorString());
        reply->deleteLater();
        return;
    }

    QByteArray responseData = reply->readAll();
    qDebug() << "API response:" << responseData;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(responseData);
    if (jsonDoc.isNull()) {
        ui->resim->setText("Geçersiz JSON verisi alındı.");
        reply->deleteLater();
        return;
    }

    QJsonObject rootObj = jsonDoc.object();
    QJsonArray items = rootObj["items"].toArray();

    if (items.isEmpty()) {
        ui->resim->setText("Kitap bulunamadı.");
        reply->deleteLater();
        return;
    }

    QJsonObject volumeInfo = items[0].toObject()["volumeInfo"].toObject();
    QString imageUrl = volumeInfo["imageLinks"].toObject()["thumbnail"].toString();

    if (imageUrl.isEmpty()) {
        ui->resim->setText("Kapak bulunamadı.");
        reply->deleteLater();
        return;
    }

    QUrl imgUrl(imageUrl);
    QNetworkRequest imageRequest(imgUrl);
    QNetworkReply* imageReply = networkManager->get(imageRequest);

    connect(imageReply, &QNetworkReply::finished, this, &kitap_2377::onImageDownloaded);

    reply->deleteLater();
}

void kitap_2377::onImageDownloaded()
{
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    if (reply->error() != QNetworkReply::NoError) {
        ui->resim->setText("Resim yükleme hatası: " + reply->errorString());
        reply->deleteLater();
        return;
    }

    QByteArray imageData = reply->readAll();
    QPixmap pixmap;
    if (!pixmap.loadFromData(imageData)) {
        ui->resim->setText("Resim verisi yüklenemedi.");
        reply->deleteLater();
        return;
    }

    ui->resim->setPixmap(pixmap.scaled(200, 300, Qt::KeepAspectRatio));

    reply->deleteLater();
}


