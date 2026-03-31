#include "Sudoku.h"
#include "ui_Sudoku.h"

#include <QActionGroup>
#include <QMessageBox>
#include "Board.h"

Sudoku::Sudoku(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Sudoku) {
    ui->setupUi(this);

    QActionGroup* group = new QActionGroup(this);
    group->setExclusive(true);
    group->addAction(ui->actionEasy);
    group->addAction(ui->actionMedium);
    group->addAction(ui->actionHard);

    QObject::connect(ui->actionNewGame, SIGNAL(triggered()), ui->board, SLOT(renew()));
    QObject::connect(ui->actionClear, SIGNAL(triggered()), ui->board, SLOT(clear()));
    QObject::connect(ui->actionExit, SIGNAL(triggered()), qApp, SLOT(quit()));
    QObject::connect(group, SIGNAL(triggered(QAction*)), this, SLOT(changeMode(QAction*)));
    QObject::connect(ui->board, SIGNAL(completed(double)), this, SLOT(showProgres(double)));
    QObject::connect(ui->actionSobre, SIGNAL(triggered()), this, SLOT(showAbout()));

    this->showProgres(0);

    this->adjustSize();
    this->setFixedSize(this->size());
}

Sudoku::~Sudoku() {
    delete ui;
}

void Sudoku::changeMode(QAction* action) {
    DefaultBoards::Mode mode;

    if (action == ui->actionEasy)
        mode = DefaultBoards::Easy;
    else if (action == ui->actionMedium)
        mode = DefaultBoards::Medium;
    else if (action == ui->actionHard)
        mode = DefaultBoards::Hard;
    else {
        Q_UNREACHABLE();
        qApp->exit();
    }

    ui->board->setMode(mode);
}

void Sudoku::showAbout() {
    QMessageBox::information(this, tr("On"), tr("Sudoku"));
}

void Sudoku::showProgres(double progres)
{
    ui->statusBar->showMessage(QString("Progres: %1%").arg(QString::number(progres, 'f', 2)));
}
