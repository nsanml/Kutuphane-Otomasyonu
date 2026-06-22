
#include "main_2377.h"
#include "ui_main_2377.h"
#include "uye_2377.h"
#include "kitap_2377.h"
#include "odunc_al_2377.h"
#include "odunc_ver_2377.h"
#include "giris_2377.h"

main_2377::main_2377(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::main_2377)
{
    ui->setupUi(this);
    db.setDatabaseName("C:/Users/Lenovo/Desktop/2377.db");
    if(!db.open())
    {
        ui->statusbar->showMessage("Veritabanına bağlanılamadı.");
    }
    else
    {
        ui->statusbar->showMessage("Veritabanına bağlanıldı.");
    }
    this->hide();
    giris_2377 *giris=new giris_2377(db,this);
    connect(giris, &giris_2377::girisBasarili, this, &main_2377::gosterAnaUi);
    giris->show();

}
void main_2377::gosterAnaUi()
{
    this->show();
}
main_2377::~main_2377()
{
    delete ui;
}

void main_2377::on_uye_button_clicked()
{
    uye_2377 *uye=new uye_2377(db,this);
    uye->show();
}


void main_2377::on_kitap_button_clicked()
{
    kitap_2377 *kitap=new kitap_2377(db,this);
    kitap->show();
}


void main_2377::on_al_button_clicked()
{
    odunc_al_2377 *a=new odunc_al_2377(db,this);
    a->show();
}


void main_2377::on_ver_button_clicked()
{
    odunc_ver_2377 *v=new odunc_ver_2377(db,this);
    v->show();
}

