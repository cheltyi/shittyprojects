#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFileInfo>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->plainTextEdit->setReadOnly(true);
    ui->lineEdit_2->setStyleSheet("QLineEdit { background: transparent; border: none; }");
    ui->lineEdit_2->setReadOnly(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::changeLineEdit(QColor color, QString text) {
    if (!ui->lineEdit_2) return;

    if (!text.isEmpty()) {
        ui->lineEdit_2->setVisible(true);
    }

    QPalette plt = ui->lineEdit_2->palette();
    plt.setColor(QPalette::Text, color);
    ui->lineEdit_2->setPalette(plt);
    ui->lineEdit_2->setText(text);
}

void MainWindow::on_okButton_clicked()
{
    QString filename = ui->lineEdit->text().trimmed();
    if (filename.isEmpty()){
        changeLineEdit(Qt::yellow, "No text provided.");
        return;
    }
    QFileInfo path(filename);
    if (!path.exists()){
        changeLineEdit(Qt::red, "Path does not exist.");
        return;
    }

    if (path.isDir()) {
        changeLineEdit(Qt::yellow, "Path is a directory, not a file.");
        return;
    }
    ui->lineEdit->setModified(false);

    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        changeLineEdit(Qt::red, "Cannot open file.");
        return;
    }
    QTextStream in(&file);
    ui->plainTextEdit->setPlainText(in.readAll());
    file.close();

    changeLineEdit(Qt::green, "File read successfully.");
}
void MainWindow::on_selectButton_clicked()
{
    QString filename = QFileDialog::getOpenFileName(this,
                                            tr("choose file"),
                                            QDir::homePath(),
                                            tr("Text files (*.txt *.log *.json *.md *.csv *.ini *.cfg *.xml *.yaml *.yml *.toml *.html *.css *.sql *.bat *.sh *.php *.cpp *.c *.h *.hpp *.rs *.asm *.py *.rtf *.asc);;All files (*.*)"));
    if (filename.isEmpty()) {
        return;
    }
    ui->lineEdit->setText(filename);
}
