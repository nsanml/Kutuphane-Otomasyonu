
#ifndef BORC_2377_H
#define BORC_2377_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QApplication>
#include <QMessageBox>
#include <QIcon>

namespace Ui {
class borc_2377;
}

class borc_2377 : public QMainWindow
{
    Q_OBJECT

public:
    explicit borc_2377(QSqlDatabase db, QString uyeNo, QWidget *parent = nullptr);
    ~borc_2377();
    void listele();

private slots:
    void on_odunc_teslim_table_clicked(const QModelIndex &index);

    void on_pushButton_clicked();

private:
    Ui::borc_2377 *ui;
    QSqlDatabase db;
    QString uyeNo;
    QSqlQuery sorgu;
    QSqlQueryModel *model;
    QMessageBox msgBox;
    int uye_no, kitap_no;
};

#endif // BORC_2377_H
