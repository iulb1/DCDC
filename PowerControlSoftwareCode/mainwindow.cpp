#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QSerialPort"
#include "QSerialPortInfo"
#include "QDebug"
#include "QMessageBox "
#include "QTimer"

QSerialPort *serialIo = nullptr;


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->pushButtonCurrentSet->setEnabled(false);
    ui->pushButtonVoltageSet->setEnabled(false);
    ui->textBrowserMode->setText("未连接");

    addSerialPort();

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(onTimeout()));
}

MainWindow::~MainWindow()
{
    closeSerialPort();
    delete ui;
}

/**
 * @brief MainWindow::addSerialPort 扫描本地电脑上存在的可用串口并添加到下拉选项框中
 */
void MainWindow::addSerialPort()
{
    QStringList listPort;
    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
        listPort<<info.portName();
    }
    listPort.sort();
    ui->comboBoxSerialPort->clear();
    ui->comboBoxSerialPort->addItems(listPort);
}

/**
 * @brief MainWindow::openSerialPort
 * @param port 传入需要打开的串口名称
 * @return true：开启成功 false：开始失败
 */
bool MainWindow::openSerialPort(QString port)
{
    if (nullptr == serialIo)
    {
        serialIo = new QSerialPort;
        //QObject::connect(serialIo,&QSerialPort::readyRead,this,&MainWindow::ReceiveData);
        QObject::connect(serialIo,SIGNAL(readyRead()),this,SLOT(serialPortReceiveDataHandle()));
    }
    serialIo->setPortName(port);
    serialIo->setBaudRate(115200);
    serialIo->setDataBits(QSerialPort::Data8);
    serialIo->setParity(QSerialPort::NoParity);
    serialIo->setStopBits(QSerialPort::OneStop);   //停止位
    serialIo->setFlowControl(QSerialPort::NoFlowControl);

    if(serialIo->open(QIODevice::ReadWrite)){
        qDebug()<<"串口已打开,读写模式";
        return true;
    }else{
        qDebug()<<"串口打开异常"<<serialIo->errorString();
        serialIo->clearError();
        return false;
    }
}


void MainWindow::closeSerialPort()
{
    if (nullptr != serialIo)
    {
        serialIo->clear();
        serialIo->close();
        delete(serialIo);
        serialIo = nullptr;
    }
}

void MainWindow::on_pushButtonRefresh_clicked()
{
    addSerialPort();
}

/**
 * @brief MainWindow::on_pushButton_openCloseCom_clicked 打开/关闭串口
 */
void MainWindow::on_pushButtonOpenCloseCOM_clicked()
{
    QMessageBox MBox;
    if (!ui->pushButtonOpenCloseCOM->text().compare("打开"))
    {
        if (openSerialPort(ui->comboBoxSerialPort->currentText()))
        {
            ui->pushButtonOpenCloseCOM->setText("关闭");
            ui->pushButtonRefresh->setEnabled(false);
            ui->comboBoxSerialPort->setEnabled(false);
            ui->pushButtonCurrentSet->setEnabled(true);
            ui->pushButtonVoltageSet->setEnabled(true);
            timer->start(500);
        }
        else
        {
            MBox.information(this, "错误", "串口被占用或不存在",QMessageBox::Ok,QMessageBox::Ok);
        }

    }
    else
    {
        ui->pushButtonOpenCloseCOM->setText("打开");
        ui->pushButtonRefresh->setEnabled(true);
        ui->comboBoxSerialPort->setEnabled(true);
        ui->pushButtonCurrentSet->setEnabled(false);
        ui->pushButtonVoltageSet->setEnabled(false);
        timer->stop();
        closeSerialPort();
        ui->textBrowserMode->setText("未连接");
    }
}

/**
 * @brief 处理获取状态的返回值
 * 
 */
void MainWindow::serialPortReceiveDataHandle()
{
    QString hex_data;
    uint8_t status = 0;
    double voltage = 0;
    double current = 0;
    if (serialIo->bytesAvailable())
    {
        QByteArray recv_data=serialIo->readAll();
        status = frameCheck(recv_data);
        if (status != 1)
        {
            qDebug()<<"frame check failed";
            hex_data = recv_data.toHex();
            qDebug() << hex_data;
            return ;
        }
        hex_data = recv_data.toHex();
        qDebug() << hex_data;
        //获取电压、电流
        if ((recv_data.at(2) == 0x03) && (recv_data.at(4) == 0x03))
        {
            voltage = ((uint8_t)recv_data.at(6) << 8 | (uint8_t)recv_data.at(7))/1000.0;
            current = ((uint8_t)recv_data.at(8) << 8 | (uint8_t)recv_data.at(9))/1000.0;
            ui->lcdNumberVoltage->display(voltage);
            ui->lcdNumberCurrent->display(current);
        }
        if (recv_data.at(5) == 1)
        {
            ui->textBrowserMode->setText("C.V");
        }
        else
        {
            ui->textBrowserMode->setText("C.C");
        }

    }
}

void MainWindow::onTimeout()
{

    QByteArray frame;
    QString hex_data;
    //qDebug()<<"onTimeout";
    //定时获取状态
    createCommuncationFrame(frame, FUNC_GET_STATUS);
    serialIo->write(frame);
}

void MainWindow::createCommuncationFrame(QByteArray &frame, frameFunc func, uint16_t value)
{
    // A5 5A 01 01 03
    frame.clear();
    frame.append(0xA5);
    frame.append(0x5A);
    if ((func == FUNC_SET_VOLTAGE) || (func == FUNC_SET_CURRENT))
    {
        frame.append(0x01); // 帧类型
        frame.append(0x03); // 荷载长度
        if (func == FUNC_SET_VOLTAGE)
        {
            frame.append(0x01); // 功能：电压
        }
        else
        {
            frame.append(0x02); // 功能：电流
        }
        frame.append((value >> 8) & 0xFF);
        frame.append(value & 0xFF);
    }
    else    //(func == FUNC_GET_STATUS)
    {
        frame.append(0x02); // 帧类型
        frame.append(0x01); // 荷载长度
        frame.append(0x03); // 功能：状态
    }
    frame.append(checkSum(frame));

}

uint8_t MainWindow::checkSum(QByteArray &data)
{
    uint8_t checksum = 0;
    uint8_t checksum_length = data.at(3) + 2;
    
    for (int i = 2; i < checksum_length+2; i++)
    {
        checksum += (uint8_t)data.at(i);
    }

    return checksum;
}

/**
 * @brief 检查帧的合法性，帧头、长度、校验和
 * 
 * @param frame 
 * @return uint8_t 
 */
uint8_t MainWindow::frameCheck(QByteArray &frame)
{
    if (frame.length() < 5)
    {
        qDebug() << "1";
        return 0;
    }
    if (((uint8_t)frame.at(0) != 0xA5) || ((uint8_t)frame.at(1) != 0x5A))
    {
        qDebug() << "2";
        return 0;
    }
    if (frame.at(3) != (frame.length() - 5))
    {
        qDebug() << "3";
        return 0;
    }
    if ((uint8_t)frame.at(frame.length() - 1) != checkSum(frame))
    {
        qDebug() << "4";
        return 0;
    }

    return 1;
}



void MainWindow::on_pushButtonVoltageSet_clicked()
{
    uint16_t voltage = 0;
    QByteArray frame;
    voltage = ui->doubleSpinBoxVoltage->value()*1000;
    qDebug() << voltage;
    createCommuncationFrame(frame, FUNC_SET_VOLTAGE, voltage);
    serialIo->write(frame);    
}


void MainWindow::on_pushButtonCurrentSet_clicked()
{
    uint16_t current = 0;
    QByteArray frame;
    current = ui->doubleSpinBoxCurrent->value()*1000;
    createCommuncationFrame(frame, FUNC_SET_CURRENT, current);
    serialIo->write(frame);
}

