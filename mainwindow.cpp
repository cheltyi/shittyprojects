#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <qlabel.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    statusLabel = new QLabel("status: ", this);

    ui->statusBar->addWidget(statusLabel, 1);
    ui->actionBold->setChecked(false);
    ui->actionUnderline->setChecked(false);
    ui->actionItalic->setChecked(false);
    ui->actionStrikeout->setChecked(false);

    ui->actionSave->setEnabled(false);

    connect(ui->actionItalic, &QAction::toggled, ui->textEdit, &QTextEdit::setFontItalic);
    connect(ui->actionUnderline, &QAction::toggled, ui->textEdit, &QTextEdit::setFontUnderline);
    connect(ui->actionBold, &QAction::toggled, this, [this](bool checked) {
        ui->textEdit->setFontWeight(checked ? QFont::Bold : QFont::Normal);
    });
    connect(ui->actionStrikeout, &QAction::toggled, this, [this](bool checked) {
        QTextCharFormat format;
        format.setFontStrikeOut(checked);
        ui->textEdit->mergeCurrentCharFormat(format);
    });
    connect(ui->actionNew, &QAction::triggered, this, &MainWindow::onNewTriggered);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::onSaveTriggered);
    connect(ui->actionSaveAs, &QAction::triggered, this, &MainWindow::onSaveAsTriggered);
    connect(ui->actionOpen, &QAction::triggered, this, &MainWindow::onOpenTriggered);
    connect(ui->actionQuit, &QAction::triggered, this, &MainWindow::onQuitTriggered);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::changeStatus(const QString &status) {
    if (statusLabel) {
        QString message = QString("status: %1").arg(status);
        statusLabel->setText(message);
    }
}

void MainWindow::onNewTriggered() {
    ui->textEdit->clear();
    savedFileName.clear();
    changeStatus("new file");
}

void MainWindow::onSaveTriggered() {
    if (savedFileName.isEmpty()) {
        changeStatus("strange things happening here");
        return;
    }

    QFile file(savedFileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        changeStatus("write error");
        return;
    }

    QTextStream out(&file);
    out << ui->textEdit->toPlainText();

    file.close();
    changeStatus(savedFileName);
}

void MainWindow::onSaveAsTriggered() {
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save as"), "", tr("Text files (*.txt);;All files (*.*)"));

    if (fileName.isEmpty()) {
        changeStatus("no file providen");
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        changeStatus("write error");
        return;
    }

    QTextStream out(&file);
    out << ui->textEdit->toPlainText();

    file.close();
    savedFileName = fileName;
    changeStatus(savedFileName);
}

void MainWindow::onOpenTriggered() {

    QString fileName = QFileDialog::getOpenFileName(this, tr("Open file"), "/home", tr("Text files (*.txt);;All files (*.*)"));
    if (fileName.isEmpty()) {
        return;
    }
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        changeStatus("read error");
        return;
    }
    ui->actionSave->setEnabled(true);
    QTextStream in(&file);
    ui->textEdit->setPlainText(in.readAll());

    file.close();
    savedFileName = fileName;
    changeStatus(savedFileName);

}

void MainWindow::onQuitTriggered() {
    qApp->quit();
}