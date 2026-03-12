#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QFile>
#include<QStandardPaths>
#include<QMessageBox>
#include<QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QFile file(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)+"\\ToDoFile.txt");
    if(!file.open(QIODevice::ReadWrite)){
        QMessageBox::information(0,"error",file.errorString());
    }
    QTextStream in(&file);
    while(!in.atEnd()){
         QListWidgetItem *item = new QListWidgetItem(in.readLine(),ui->listWidget);
         ui->listWidget->addItem(item);
         item->setFlags(item->flags() | Qt::ItemIsEditable);
    }
    file.close();
}

MainWindow::~MainWindow()
{
    delete ui;
    QFile file(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)+"\\ToDoFile.txt");
    if(!file.open(QIODevice::ReadWrite)){
        QMessageBox::information(0,"error",file.errorString());
    }
    QTextStream out(&file);
    for(int i=0;i<ui->listWidget->count();i++){
        out<<ui->listWidget->item(i)->text()<<"\n";
    }

    file.close();
}

void MainWindow::on_pushButton_clicked()

{
    //Syntax:               new QListWidgetItem(tr("Hazel"), listWidget);
    QListWidgetItem *item = new QListWidgetItem(ui->lineEdit->text(),ui->listWidget);
    ui->listWidget->addItem(item);

    //Text selectable & editable
    item->setFlags(item->flags() |Qt::ItemIsEditable);

    //After adding one item lineedit box must be clear
    ui->lineEdit->clear();

    //After Adding on item the cursor must back to the box automatically
    ui->lineEdit->setFocus();
}


void MainWindow::on_pushButton_3_clicked()
{
    QListWidgetItem *item = ui->listWidget->takeItem(ui->listWidget->currentRow());
    delete item;
}


void MainWindow::on_pushButton_2_clicked()
{
    ui->listWidget->clear();
}

