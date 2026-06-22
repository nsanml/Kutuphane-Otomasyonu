
#ifndef UYE_2377_H
#define UYE_2377_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QApplication>
#include <QMessageBox>
#include <QIcon>


namespace Ui {
class uye_2377;
}

class uye_2377 : public QMainWindow
{
    Q_OBJECT

public:
    explicit uye_2377(QSqlDatabase,QWidget *parent = nullptr);
    ~uye_2377();
    void listele();

private slots:
    void on_uye_table_clicked(const QModelIndex &index);

    void on_kayit_clicked();

    void on_sil_clicked();

    void on_pushButton_clicked();

    void on_borc_clicked();

private:
    Ui::uye_2377 *ui;
    QSqlQuery sorgu;
    QSqlQueryModel *model;
    QMessageBox msgBox;
    QSqlDatabase db;
};

#endif // UYE_2377_H
