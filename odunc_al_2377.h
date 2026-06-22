
#ifndef ODUNC_AL_2377_H
#define ODUNC_AL_2377_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMessageBox>

namespace Ui {
class odunc_al_2377;
}

class odunc_al_2377 : public QMainWindow
{
    Q_OBJECT

public:
    explicit odunc_al_2377(QSqlDatabase,QWidget *parent = nullptr);
    ~odunc_al_2377();
    void listele();

private slots:


    void on_tumuye_clicked(const QModelIndex &index);

    void on_tumkitap_clicked(const QModelIndex &index);

    void on_odunc_al_clicked();

private:
    Ui::odunc_al_2377 *ui;
    QSqlQuery sorgu;
    QSqlQueryModel *model1;
    QSqlQueryModel *model2;
    QSqlQueryModel *model3;
    QMessageBox msgBox;
};

#endif // ODUNC_AL_2377_H
