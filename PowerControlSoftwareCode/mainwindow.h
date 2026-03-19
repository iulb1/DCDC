#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

enum frameFunc
{
    FUNC_SET_VOLTAGE = 0x01,
    FUNC_SET_CURRENT = 0x02,
    FUNC_GET_STATUS = 0x03
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void addSerialPort();
    bool openSerialPort(QString port);
    void closeSerialPort();
    void createCommuncationFrame(QByteArray &frame, frameFunc func, uint16_t value = 0);
    uint8_t checkSum(QByteArray &data);
    uint8_t frameCheck(QByteArray &frame);
private slots:
    void on_pushButtonRefresh_clicked();

    void on_pushButtonOpenCloseCOM_clicked();

    void serialPortReceiveDataHandle();

    void onTimeout();
    void on_pushButtonVoltageSet_clicked();

    void on_pushButtonCurrentSet_clicked();

private:
    Ui::MainWindow *ui;
    QTimer *timer;
};
#endif // MAINWINDOW_H
