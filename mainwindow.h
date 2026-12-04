#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>
#include <QSqlTableModel>
#include <QDateTime>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_btnLogin_clicked();

    void on_btnPatient_clicked();

    void on_btnSearch_clicked();

    void on_btnAdd_clicked();

    void on_btnEdit_clicked();

    void on_btnDelete_clicked();

private:
    Ui::MainWindow *ui;

    // 声明初始化数据库的函数
    void initDatabase();

    QString m_currentUserName; // 用于记录当前登录的用户名

    QSqlTableModel *m_patientModel = nullptr; // 患者数据模型

};
#endif // MAINWINDOW_H