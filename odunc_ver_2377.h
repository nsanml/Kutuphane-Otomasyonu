
#ifndef ODUNC_VER_2377_H
#define ODUNC_VER_2377_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QApplication>
#include <QMessageBox>
#include <QIcon>

namespace Ui {
class odunc_ver_2377;
}

class odunc_ver_2377 : public QMainWindow
{
    Q_OBJECT

public:
    explicit odunc_ver_2377(QSqlDatabase,QWidget *parent = nullptr);
    ~odunc_ver_2377();
    void listele();

private slots:
    void on_alinan_clicked(const QModelIndex &index);

    void on_oduncver_clicked();

private:
    Ui::odunc_ver_2377 *ui;
    QSqlQuery sorgu;
    QSqlQueryModel *model1;
    QSqlQueryModel *model2;
    QMessageBox msgBox;
};

#endif // ODUNC_VER_2377_H
