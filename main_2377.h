
#ifndef MAIN_2377_H
#define MAIN_2377_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMessageBox>

QT_BEGIN_NAMESPACE
namespace Ui {
class main_2377;
}
QT_END_NAMESPACE

class main_2377 : public QMainWindow
{
    Q_OBJECT

public:
    main_2377(QWidget *parent = nullptr);
    ~main_2377();

private slots:
    void on_uye_button_clicked();

    void on_kitap_button_clicked();

    void on_al_button_clicked();

    void on_ver_button_clicked();
    void gosterAnaUi();

private:
    Ui::main_2377 *ui;
    QSqlDatabase db=QSqlDatabase::addDatabase("QSQLITE");
};
#endif // MAIN_2377_H
