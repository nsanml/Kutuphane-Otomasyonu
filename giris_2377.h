
#ifndef GIRIS_2377_H
#define GIRIS_2377_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QApplication>
#include <QMessageBox>
#include <QIcon>

namespace Ui {
class giris_2377;
}

class giris_2377 : public QMainWindow
{
    Q_OBJECT
signals:
    void girisBasarili();
public:
    explicit giris_2377(QSqlDatabase, QWidget *parent = nullptr);
    ~giris_2377();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::giris_2377 *ui;
    QSqlQuery sorgu;
    QMessageBox msgBox;
    void showHataMesaji(const QString &mesaj);
};


#endif // GIRIS_2377_H
