#pragma once

#include <QMainWindow>

class CodeEditor;
class QWebEngineView;
class QLabel;

class MainWindow final : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void openFile();
    void saveFile();
    void runPreview();

private:
    void loadStarterDocument();
    CodeEditor *m_editor = nullptr;
    QWebEngineView *m_preview = nullptr;
    QLabel *m_status = nullptr;
    QString m_currentFile;
};
