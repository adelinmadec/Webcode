#pragma once
#include <QMainWindow>
#include <QHash>
#include <QPointer>
#include <QMetaObject>
class QUrl;
class CodeEditor;class QDialog;class QWebEngineView;class QLabel;class QTabWidget;class QTreeView;class QFileSystemModel;class QPlainTextEdit;class QModelIndex;
class QSplitter;
class MainWindow final:public QMainWindow{
Q_OBJECT
public:explicit MainWindow(QWidget*parent=nullptr);
private:
CodeEditor*editor()const;void addEditor(const QString&,const QString&,bool=true);void createNewFile();void createNewProject();void openFile();void showFileInExplorer(const QString&);void saveFile();void saveAll();void saveEditor(CodeEditor*,const QString&);void runPreview();void renderPreviewView(QWebEngineView*,const QString&,const QUrl&,const QString&,const QString&);void showFullscreenPreview();void appendConsole(const QString&,const QString &kind = "info");void runRuntime(const QString&);void findText();void replaceText();void goToLine();void closeTab(int);void openFromTree(const QModelIndex&);
QTabWidget*m_tabs=nullptr;QWebEngineView*m_preview=nullptr;QPointer<QDialog>m_previewWindow;QPointer<QWebEngineView>m_fullscreenPreview;QMetaObject::Connection m_previewLoadConnection;QMetaObject::Connection m_fullscreenLoadConnection;QLabel*m_status=nullptr;QTreeView*m_tree=nullptr;QFileSystemModel*m_fs=nullptr;QPlainTextEdit*m_console=nullptr;QSplitter*m_editorSplitter=nullptr;QHash<CodeEditor*,QString>m_paths;QString m_projectRoot;QString m_newFileFolder;QString m_lastPreviewContent;
};