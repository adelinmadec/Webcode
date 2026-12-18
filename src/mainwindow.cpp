#include "mainwindow.h"
#include "codeeditor.h"

#include <QAction>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QLabel>
#include <QMenuBar>
#include <QMessageBox>
#include <QSplitter>
#include <QStatusBar>
#include <QToolBar>
#include <QUrl>
#include <QWebEngineView>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("Webcode");
    resize(1440, 900);
    setMinimumSize(900, 600);

    auto *splitter = new QSplitter(Qt::Horizontal, this);
    m_editor = new CodeEditor(splitter);
    m_preview = new QWebEngineView(splitter);
    splitter->addWidget(m_editor);
    splitter->addWidget(m_preview);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({700, 700});
    setCentralWidget(splitter);

    auto *fileMenu = menuBar()->addMenu("&File");
    auto *openAction = fileMenu->addAction("&Open...");
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::openFile);
    auto *saveAction = fileMenu->addAction("&Save");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveFile);

    auto *runAction = new QAction("▶  Run", this);
    runAction->setShortcut(Qt::Key_F5);
    connect(runAction, &QAction::triggered, this, &MainWindow::runPreview);

    auto *toolbar = addToolBar("Main");
    toolbar->setMovable(false);
    toolbar->addAction(openAction);
    toolbar->addAction(saveAction);
    toolbar->addSeparator();
    toolbar->addAction(runAction);

    m_status = new QLabel("Ready  •  HTML / CSS / JavaScript");
    statusBar()->addWidget(m_status);

    setStyleSheet(R"(
        QMainWindow, QWidget { background: #101522; color: #e7edff; }
        QMenuBar, QMenu, QToolBar { background: #171f31; color: #e7edff; border: 0; }
        QMenuBar::item:selected, QMenu::item:selected { background: #293957; }
        QToolButton { padding: 7px 12px; color: #e7edff; }
        QToolButton:hover { background: #293957; border-radius: 5px; }
        QStatusBar { background: #171f31; color: #91a6c9; }
        QSplitter::handle { background: #293957; width: 3px; }
    )");

    loadStarterDocument();
}

void MainWindow::loadStarterDocument()
{
    m_editor->setPlainText(
        "<!doctype html>\n"
        "<html lang=\"en\">\n"
        "<head>\n"
        "  <meta charset=\"utf-8\">\n"
        "  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n"
        "  <title>My Webcode Project</title>\n"
        "  <style>\n"
        "    body { font-family: system-ui; background: #101522; color: white; "
        "display: grid; place-items: center; min-height: 90vh; }\n"
        "    h1 { color: #62d6ff; }\n"
        "  </style>\n"
        "</head>\n"
        "<body>\n"
        "  <main><h1>Hello, Webcode!</h1><p>Edit this page, then press Run.</p></main>\n"
        "  <script>console.log('Webcode is ready');</script>\n"
        "</body>\n"
        "</html>");
    runPreview();
}

void MainWindow::openFile()
{
    const QString path = QFileDialog::getOpenFileName(
        this, "Open web file", QString(), "Web files (*.html *.htm *.txt);;All files (*)");
    if (path.isEmpty()) return;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Webcode", "Could not open the selected file.");
        return;
    }
    m_editor->setPlainText(QString::fromUtf8(file.readAll()));
    m_currentFile = path;
    setWindowTitle(QFileInfo(path).fileName() + " — Webcode");
    runPreview();
}

void MainWindow::saveFile()
{
    QString path = m_currentFile;
    if (path.isEmpty()) {
        path = QFileDialog::getSaveFileName(this, "Save web file", "index.html",
                                            "HTML files (*.html);;All files (*)");
    }
    if (path.isEmpty()) return;
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Webcode", "Could not save the file.");
        return;
    }
    file.write(m_editor->toPlainText().toUtf8());
    m_currentFile = path;
    setWindowTitle(QFileInfo(path).fileName() + " — Webcode");
    m_status->setText("Saved  •  " + path);
}

void MainWindow::runPreview()
{
    const QString html = m_editor->toPlainText();
    const QUrl base = m_currentFile.isEmpty()
        ? QUrl("https://webcode.local/")
        : QUrl::fromLocalFile(QFileInfo(m_currentFile).absolutePath() + "/");
    m_preview->setHtml(html, base);
    m_status->setText("Preview updated  •  Press F5 to run again");
}
