#include "mainwindow.h"
#include "codeeditor.h"
#include "learndialog.h"
#include <QAction>
#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFileSystemModel>
#include <QFont>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QProcess>
#include <QSaveFile>
#include <QSplitter>
#include <QStatusBar>
#include <QTabWidget>
#include <QToolBar>
#include <QTreeView>
#include <QVBoxLayout>
#include <QWebEnginePage>
#include <QWebEngineSettings>
#include <QWebEngineView>
#include <QUrl>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextCharFormat>
#include <QColor>
#include <QClipboard>
#include <QListWidget>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QStandardPaths>
#include <QTextEdit>
#include <QTimer>
#include <functional>
class ConsolePage final:public QWebEnginePage{public:explicit ConsolePage(QObject*p=nullptr):QWebEnginePage(p){}std::function<void(QString,QString)>logger;protected:void javaScriptConsoleMessage(JavaScriptConsoleMessageLevel l,const QString&m,int line,const QString&s)override{if(logger)logger(QString("[%1:%2] %3").arg(s).arg(line).arg(m),l==InfoMessageLevel?"info":l==WarningMessageLevel?"warning":"error");}};
MainWindow::MainWindow(QWidget*p):QMainWindow(p){
setWindowTitle("Webcode — Nebula Studio");resize(1500,950);setMinimumSize(1050,650);
m_tabs=new QTabWidget(this);m_tabs->setTabsClosable(true);m_tabs->setMovable(true);connect(m_tabs,&QTabWidget::tabCloseRequested,this,&MainWindow::closeTab);
m_fs=new QFileSystemModel(this);m_fs->setRootPath(QDir::homePath());m_fs->setNameFilters({"*.html","*.htm","*.css","*.js","*.mjs","*.cjs","*.json","*.php","*.txt","*.svg","*.xml","*.md"});m_fs->setNameFilterDisables(false);
m_tree=new QTreeView(this);m_tree->setModel(m_fs);m_tree->setRootIndex(m_fs->index(QDir::homePath()));m_tree->setHeaderHidden(true);for(int i=1;i<4;++i)m_tree->hideColumn(i);m_tree->setMinimumWidth(190);connect(m_tree,&QTreeView::doubleClicked,this,&MainWindow::openFromTree);
m_tree->setContextMenuPolicy(Qt::CustomContextMenu);
connect(m_tree,&QTreeView::customContextMenuRequested,this,[this](const QPoint&pos){
 QModelIndex idx=m_tree->indexAt(pos);QString base=idx.isValid()?(m_fs->isDir(idx)?m_fs->filePath(idx):m_fs->fileInfo(idx).absolutePath()):m_projectRoot;
 if(base.isEmpty())base=QDir::homePath();QMenu menu(this);
 QAction*nf=menu.addAction("New file…");QAction*nd=menu.addAction("New folder…");menu.addSeparator();QAction*rn=menu.addAction("Rename…");QAction*del=menu.addAction("Delete…");
 QAction*chosen=menu.exec(m_tree->viewport()->mapToGlobal(pos));
 if(chosen==nf){m_newFileFolder=base;createNewFile();}
 else if(chosen==nd){bool ok=false;QString name=QInputDialog::getText(this,"New folder","Folder name:",QLineEdit::Normal,{},&ok);if(ok&&!name.isEmpty()&&!QDir().mkdir(base+"/"+name))QMessageBox::warning(this,"Webcode","Could not create folder.");}
 else if(chosen==rn&&idx.isValid()){bool ok=false;QString old=m_fs->filePath(idx);QString name=QInputDialog::getText(this,"Rename","New name:",QLineEdit::Normal,QFileInfo(old).fileName(),&ok);if(ok&&!name.isEmpty()&&!QFile::rename(old,QFileInfo(old).absolutePath()+"/"+name))QMessageBox::warning(this,"Webcode","Could not rename item.");}
 else if(chosen==del&&idx.isValid()){QString old=m_fs->filePath(idx);if(QMessageBox::question(this,"Delete","Delete "+QFileInfo(old).fileName()+"?")==QMessageBox::Yes){if(m_fs->isDir(idx))QDir(old).removeRecursively();else QFile::remove(old);}}
});
auto*left=new QSplitter(Qt::Horizontal);m_editorSplitter=left;left->addWidget(m_tree);left->addWidget(m_tabs);left->setChildrenCollapsible(true);left->setCollapsible(0,true);left->setHandleWidth(5);left->setStretchFactor(0,0);left->setStretchFactor(1,1);left->setSizes({0,900});m_tree->setMinimumWidth(0);m_tree->hide();m_tabs->setMinimumWidth(340);
auto*right=new QWidget;auto*layout=new QVBoxLayout(right);layout->setContentsMargins(0,0,0,0);auto*bar=new QToolBar("Preview");auto*refresh=bar->addAction("↻ Refresh");connect(refresh,&QAction::triggered,this,[this]{runPreview();});auto*full=bar->addAction("⛶ Full screen");connect(full,&QAction::triggered,this,[this]{runPreview();showFullscreenPreview();});auto*zin=bar->addAction("A+");connect(zin,&QAction::triggered,this,[this]{m_preview->setZoomFactor(qMin(2.0,m_preview->zoomFactor()+.1));});auto*zout=bar->addAction("A−");connect(zout,&QAction::triggered,this,[this]{m_preview->setZoomFactor(qMax(.5,m_preview->zoomFactor()-.1));});m_preview=new QWebEngineView;auto*page=new ConsolePage(m_preview);m_preview->setPage(page);page->logger=[this](QString s,QString k){appendConsole(s,k);};m_preview->settings()->setAttribute(QWebEngineSettings::JavascriptEnabled,true);m_preview->settings()->setAttribute(QWebEngineSettings::LocalContentCanAccessFileUrls,true);m_preview->settings()->setAttribute(QWebEngineSettings::LocalContentCanAccessRemoteUrls,true);layout->addWidget(bar);layout->addWidget(m_preview,4);m_console=new QPlainTextEdit;m_console->setReadOnly(true);m_console->setMaximumBlockCount(3000);m_console->setPlaceholderText("Developer console — JavaScript logs and errors");m_console->setMaximumHeight(190);layout->addWidget(m_console,1);
auto*split=new QSplitter(Qt::Horizontal);split->addWidget(left);split->addWidget(right);split->setChildrenCollapsible(false);split->setHandleWidth(6);left->setMinimumWidth(340);right->setMinimumWidth(320);m_preview->setMinimumWidth(280);m_console->setMinimumHeight(70);split->setStretchFactor(0,3);split->setStretchFactor(1,2);split->setSizes({900,600});setCentralWidget(split);
auto*workspaceBar=addToolBar("Workspace");workspaceBar->setMovable(false);auto*explorerAction=workspaceBar->addAction("☰ Explorer");explorerAction->setCheckable(true);explorerAction->setShortcut(QKeySequence("Ctrl+B"));explorerAction->setToolTip("Show or hide the project explorer (Ctrl+B)");connect(explorerAction,&QAction::toggled,this,[this](bool visible){if(!m_editorSplitter)return;if(visible){m_tree->show();m_editorSplitter->setSizes({250,650});m_tree->setFocus();}else{m_tree->hide();m_editorSplitter->setSizes({0,900});}});
auto*learnAction=workspaceBar->addAction("ⓘ Apprendre");learnAction->setToolTip("Ouvrir le guide complet pour apprendre à coder");learnAction->setShortcut(QKeySequence("F1"));connect(learnAction,&QAction::triggered,this,[this]{LearnDialog dialog(this);dialog.exec();});
auto add=[this](QMenu*m,QString label,QKeySequence key,std::function<void()>fn){QAction*a=m->addAction(label);if(!key.isEmpty())a->setShortcut(key);connect(a,&QAction::triggered,this,[fn]{fn();});};
auto*f=menuBar()->addMenu("&File");add(f,"New file…",QKeySequence::New,[this]{createNewFile();});add(f,"New project…",QKeySequence("Ctrl+Shift+N"),[this]{createNewProject();});add(f,"Open…",QKeySequence::Open,[this]{openFile();});add(f,"Save",QKeySequence::Save,[this]{saveFile();});add(f,"Save all",QKeySequence("Ctrl+Shift+S"),[this]{saveAll();});add(f,"Open project folder…",QKeySequence("Ctrl+K"),[this]{QString p=QFileDialog::getExistingDirectory(this,"Open project",QDir::homePath());if(!p.isEmpty()){m_projectRoot=p;m_tree->setRootIndex(m_fs->setRootPath(p));}});
auto*ed=menuBar()->addMenu("&Edit");add(ed,"Undo",QKeySequence::Undo,[this]{if(editor())editor()->undo();});add(ed,"Redo",QKeySequence::Redo,[this]{if(editor())editor()->redo();});add(ed,"Find…",QKeySequence::Find,[this]{findText();});add(ed,"Replace…",QKeySequence("Ctrl+H"),[this]{replaceText();});add(ed,"Go to line…",QKeySequence("Ctrl+G"),[this]{goToLine();});
auto*r=menuBar()->addMenu("&Run");add(r,"Run / Preview",QKeySequence(Qt::Key_F5),[this]{runPreview();});add(r,"Run JavaScript with Node.js",QKeySequence("Ctrl+F5"),[this]{runRuntime("node");});add(r,"Run PHP with PHP CLI",QKeySequence("Ctrl+Alt+F5"),[this]{runRuntime("php");});
auto*v=menuBar()->addMenu("&View");v->addAction(explorerAction);v->addSeparator();add(v,"Toggle console",QKeySequence("Ctrl+Shift+C"),[this]{m_console->setVisible(!m_console->isVisible());});add(v,"Toggle preview",QKeySequence("Ctrl+Shift+P"),[this]{m_preview->setVisible(!m_preview->isVisible());});add(v,"Preview full screen",QKeySequence("Ctrl+Shift+F"),[this]{runPreview();showFullscreenPreview();});add(v,"Clear console",QKeySequence("Ctrl+L"),[this]{m_console->clear();});
auto*previewTimer=new QTimer(this);previewTimer->setInterval(10000);connect(previewTimer,&QTimer::timeout,this,[this]{auto*current=editor();if(!current)return;const QString source=current->toPlainText();if(source!=m_lastPreviewContent)runPreview();});previewTimer->start();
QStringList snippets = {
    QString::fromUtf8(R"WEB(<!doctype html>
<html lang="en">
<head><meta charset="UTF-8"><title>My page</title></head>
<body>
  <h1>Hello!</h1>
  <p>My first page.</p>
</body>
</html>)WEB"),
    QString::fromUtf8(R"WEB(body {
  margin: 0;
  font-family: system-ui, sans-serif;
  background: #f4f6f8;
}

h1 { color: #168ac4; })WEB"),
    QString::fromUtf8(R"WEB(const button = document.querySelector("#myButton");
button.addEventListener("click", () => {
  alert("Hello!");
});)WEB"),
    QString::fromUtf8(R"WEB(const title = document.querySelector("h1");
if (title) {
  title.textContent = "My updated title";
})WEB"),
    QString::fromUtf8(R"WEB(<?php
declare(strict_types=1);
$name = "Webcode";
echo "Hello, " . htmlspecialchars($name);
?>)WEB"),
    QString::fromUtf8(R"WEB({
  "name": "My project",
  "version": "1.0.0",
  "enabled": true
})WEB")
};
m_status=new QLabel("Ready • HTML / CSS / JavaScript / PHP");statusBar()->addWidget(m_status);
setStyleSheet("QMainWindow,QWidget{background:#101522;color:#e7edff;}QMenuBar,QMenu,QToolBar{background:#171f31;color:#e7edff;border:0;}QMenuBar::item:selected,QMenu::item:selected{background:#293957;}QToolButton{padding:7px 12px;color:#e7edff;}QToolButton:hover{background:#293957;border-radius:5px;}QStatusBar{background:#171f31;color:#91a6c9;}QTabWidget::pane{border:1px solid #293957;}QTabBar::tab{background:#171f31;padding:9px 15px;border:1px solid #293957;}QTabBar::tab:selected{background:#263651;color:#62d6ff;}QTreeView{background:#131b2a;border:0;outline:0;}QTreeView::item{padding:5px;}QTreeView::item:selected{background:#29415f;}QSplitter::handle{background:#293957;width:3px;}QPlainTextEdit{background:#0d1320;color:#cbd8ef;border:0;}");
addEditor({},"<!doctype html>\n<html lang=\"en\">\n<head><meta charset=\"utf-8\"><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\"><title>My Webcode Project</title><style>body{font-family:system-ui;background:#101522;color:white;display:grid;place-items:center;min-height:90vh}h1{color:#62d6ff}</style></head>\n<body><main><h1>Hello, Webcode!</h1><p>Edit and press Run.</p></main><script>console.log('Webcode is ready');</script></body></html>");runPreview();
}
CodeEditor*MainWindow::editor()const{return qobject_cast<CodeEditor*>(m_tabs->currentWidget());}
void MainWindow::addEditor(const QString&p,const QString&c,bool select){auto*e=new CodeEditor;e->setPlainText(c);e->setLanguage(QFileInfo(p).suffix().isEmpty()?"html":QFileInfo(p).suffix());m_paths.insert(e,p);int i=m_tabs->addTab(e,p.isEmpty()?"Untitled":QFileInfo(p).fileName());if(select)m_tabs->setCurrentIndex(i);connect(e->document(),&QTextDocument::modificationChanged,this,[this,e](bool d){int i=m_tabs->indexOf(e);if(i>=0){QString s=m_tabs->tabText(i);if(d&&!s.startsWith("* "))m_tabs->setTabText(i,"* "+s);else if(!d&&s.startsWith("* "))m_tabs->setTabText(i,s.mid(2));}});}
void MainWindow::createNewFile(){
 QDialog dlg(this);dlg.setWindowTitle("Create a new file");dlg.setMinimumWidth(480);
 auto*form=new QFormLayout(&dlg);
 auto*name=new QLineEdit("index.html",&dlg);
 auto*type=new QComboBox(&dlg);
 type->addItem("HTML page (.html)","html");type->addItem("CSS stylesheet (.css)","css");type->addItem("JavaScript (.js)","js");type->addItem("JSON (.json)","json");type->addItem("PHP (.php)","php");type->addItem("Text (.txt)","txt");type->addItem("SVG image (.svg)","svg");type->addItem("XML (.xml)","xml");type->addItem("Markdown (.md)","md");
 auto*folder=new QLineEdit(!m_newFileFolder.isEmpty()?m_newFileFolder:(m_projectRoot.isEmpty()?QDir::homePath():m_projectRoot),&dlg);m_newFileFolder.clear();auto*browse=new QPushButton("Browse…",&dlg);auto*row=new QWidget(&dlg);auto*rowLayout=new QHBoxLayout(row);rowLayout->setContentsMargins(0,0,0,0);rowLayout->addWidget(folder,1);rowLayout->addWidget(browse);
 connect(browse,&QPushButton::clicked,&dlg,[this,folder]{QString d=QFileDialog::getExistingDirectory(this,"Choose destination folder",folder->text());if(!d.isEmpty())folder->setText(d);});
 connect(type,qOverload<int>(&QComboBox::currentIndexChanged),&dlg,[name,type](int){QString base=QFileInfo(name->text()).completeBaseName();if(base.isEmpty())base="index";name->setText(base+"."+type->currentData().toString());});
 form->addRow("File name:",name);form->addRow("File type:",type);form->addRow("Create in folder:",row);
 auto*buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dlg);buttons->button(QDialogButtonBox::Ok)->setText("Create");form->addRow(buttons);connect(buttons,&QDialogButtonBox::accepted,&dlg,&QDialog::accept);connect(buttons,&QDialogButtonBox::rejected,&dlg,&QDialog::reject);
 if(dlg.exec()!=QDialog::Accepted)return;
 QString filename=name->text().trimmed();QDir dest(folder->text().trimmed());
 if(filename.isEmpty()||!dest.exists()||QFileInfo(filename).fileName()!=filename||filename=="."||filename==".."){QMessageBox::warning(this,"Webcode","Enter a valid file name (without a folder path) and choose an existing destination folder.");return;}
 const QString wantedExtension=type->currentData().toString();if(QFileInfo(filename).suffix().isEmpty())filename+="."+wantedExtension;else if(QFileInfo(filename).suffix().compare(wantedExtension,Qt::CaseInsensitive)!=0){QMessageBox::warning(this,"Webcode","The file extension does not match the selected file type (."+wantedExtension+").");return;}
 QString path=dest.filePath(filename);if(QFileInfo::exists(path)){QMessageBox::warning(this,"Webcode","This file already exists. Choose another name.");return;}
 QString starter;
  if (wantedExtension == "html") {
    starter = QString::fromUtf8(R"WEB(<!doctype html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>)WEB") + QFileInfo(filename).completeBaseName() + QString::fromUtf8(R"WEB(</title>
  <link rel="stylesheet" href="style.css">
</head>
<body>
  <header>
    <h1>Welcome</h1>
  </header>
  <main>
    <p>Start building your page here.</p>
  </main>
  <script src="script.js"></script>
</body>
</html>
)WEB");
  } else if (wantedExtension == "css") {
    starter = QString::fromUtf8(R"WEB(/* ========================================
   Stylesheet
   ======================================== */

/* 1. Base styles */
* {
  box-sizing: border-box;
}

body {
  margin: 0;
  font-family: system-ui, sans-serif;
}

/* 2. Layout */


/* 3. Components */


/* 4. Responsive styles */
@media (max-width: 768px) {

}
)WEB");
  } else if (wantedExtension == "js" || wantedExtension == "mjs" || wantedExtension == "cjs") {
    starter = QString::fromUtf8(R"WEB("use strict";

// ========================================
// Main application
// ========================================

function init() {
  // Your code starts here
}

document.addEventListener("DOMContentLoaded", init);
)WEB");
  } else if (wantedExtension == "json") {
    starter = QString::fromUtf8(R"WEB({
  "name": ")WEB") + QFileInfo(filename).completeBaseName() + QString::fromUtf8(R"WEB(",
  "version": "1.0.0",
  "description": "",
  "data": {}
}
)WEB");
  } else if (wantedExtension == "php") {
    starter = QString::fromUtf8(R"WEB(<?php
declare(strict_types=1);

// ========================================
// )WEB") + QFileInfo(filename).completeBaseName() + QString::fromUtf8(R"WEB(
// ========================================

function main(): void
{
    // Your code starts here
}

main();
)WEB");
  } else if (wantedExtension == "svg") {
    starter = QString::fromUtf8(R"WEB(<?xml version="1.0" encoding="UTF-8"?>
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 800 600">
  <title>New graphic</title>
  <desc>Describe your graphic here.</desc>
  <!-- Add SVG elements here -->
</svg>
)WEB");
  } else if (wantedExtension == "xml") {
    starter = QString::fromUtf8(R"WEB(<?xml version="1.0" encoding="UTF-8"?>
<root>
  <!-- Add your content here -->
</root>
)WEB");
  } else if (wantedExtension == "md") {
    starter = "# " + QFileInfo(filename).completeBaseName() + QString::fromUtf8(R"WEB(

## Overview

Write your introduction here.

## Details

- Item 1
- Item 2

## Notes
)WEB");
  } else {
    starter.clear();
  }
 QFile file(path);if(!file.open(QIODevice::WriteOnly|QIODevice::Text)){QMessageBox::warning(this,"Webcode",file.errorString());return;}file.write(starter.toUtf8());file.close();
 if(m_projectRoot.isEmpty()){m_projectRoot=dest.absolutePath();m_tree->setRootIndex(m_fs->setRootPath(m_projectRoot));}
 addEditor(path,QString());
}
void MainWindow::createNewProject(){
 QDialog dlg(this);dlg.setWindowTitle("Create a new project");dlg.setMinimumWidth(500);
 auto*form=new QFormLayout(&dlg);auto*name=new QLineEdit("MyWebsite",&dlg);
 auto*parentDir=new QLineEdit(QDir::homePath(),&dlg);auto*browse=new QPushButton("Browse…",&dlg);
 auto*row=new QWidget(&dlg);auto*rowLayout=new QHBoxLayout(row);rowLayout->setContentsMargins(0,0,0,0);rowLayout->addWidget(parentDir,1);rowLayout->addWidget(browse);
 auto*kind=new QComboBox(&dlg);kind->addItem("Website (HTML + CSS + JavaScript)","website");kind->addItem("HTML only","html");kind->addItem("Empty project folder","empty");
 connect(browse,&QPushButton::clicked,&dlg,[this,parentDir]{QString d=QFileDialog::getExistingDirectory(this,"Choose where to create the project",parentDir->text());if(!d.isEmpty())parentDir->setText(d);});
 form->addRow("Project name:",name);form->addRow("Project location:",row);form->addRow("Project template:",kind);
 auto*buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dlg);buttons->button(QDialogButtonBox::Ok)->setText("Create");form->addRow(buttons);connect(buttons,&QDialogButtonBox::accepted,&dlg,&QDialog::accept);connect(buttons,&QDialogButtonBox::rejected,&dlg,&QDialog::reject);
 if(dlg.exec()!=QDialog::Accepted)return;
 QString projectName=name->text().trimmed();QDir parent(parentDir->text().trimmed());
 if(projectName.isEmpty()||!parent.exists()||QFileInfo(projectName).fileName()!=projectName||projectName=="."||projectName==".."){QMessageBox::warning(this,"Webcode","Enter a valid project folder name and choose an existing parent folder.");return;}
 QString projectPath=parent.filePath(projectName);if(QFileInfo::exists(projectPath)){QMessageBox::warning(this,"Webcode","A file or folder with this project name already exists.");return;}
 if(!QDir().mkpath(projectPath)){QMessageBox::warning(this,"Webcode","Could not create the project folder.");return;}
 if(kind->currentData()=="website"){
  QFile html(projectPath+"/index.html");if(html.open(QIODevice::WriteOnly|QIODevice::Text)){html.write("<!doctype html>\n<html lang=\"en\">\n<head>\n  <meta charset=\"utf-8\">\n  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n  <title>"+projectName.toUtf8()+"</title>\n  <link rel=\"stylesheet\" href=\"style.css\">\n</head>\n<body>\n  <h1>Hello, "+projectName.toUtf8()+"!</h1>\n  <script src=\"script.js\"></script>\n</body>\n</html>\n");html.close();}
  QFile css(projectPath+"/style.css");if(css.open(QIODevice::WriteOnly|QIODevice::Text)){css.write("body { font-family: system-ui, sans-serif; margin: 2rem; }\nh1 { color: #168ac4; }\n");css.close();}
  QFile js(projectPath+"/script.js");if(js.open(QIODevice::WriteOnly|QIODevice::Text)){js.write("console.log('Project ready');\n");js.close();}
 }else if(kind->currentData()=="html"){
  QFile html(projectPath+"/index.html");if(html.open(QIODevice::WriteOnly|QIODevice::Text)){html.write("<!doctype html>\n<html lang=\"en\">\n<head><meta charset=\"utf-8\"><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\"><title>"+projectName.toUtf8()+"</title></head>\n<body>\n</body>\n</html>\n");html.close();}
 }
 m_projectRoot=projectPath;m_tree->setRootIndex(m_fs->setRootPath(projectPath));
 if(QFileInfo::exists(projectPath+"/index.html"))openFromTree(m_fs->index(projectPath+"/index.html"));
 m_status->setText("Project created");
}
void MainWindow::showFileInExplorer(const QString &filePath)
{
    if (filePath.isEmpty() || !m_fs || !m_tree || !m_editorSplitter) return;

    const QFileInfo info(filePath);
    const QString folder = info.absolutePath();
    if (folder.isEmpty() || !QDir(folder).exists()) return;

    // Make the opened file's real parent folder the Explorer root, so all
    // sibling files and subfolders belonging to that project are visible.
    m_projectRoot = folder;
    const QModelIndex rootIndex = m_fs->setRootPath(folder);
    m_tree->setRootIndex(rootIndex);
    m_tree->expand(rootIndex);

    m_tree->show();
    m_editorSplitter->setSizes({250, 650});

    const QModelIndex fileIndex = m_fs->index(info.absoluteFilePath());
    if (fileIndex.isValid()) {
        m_tree->setCurrentIndex(fileIndex);
        m_tree->scrollTo(fileIndex, QAbstractItemView::PositionAtCenter);
    }
}

void MainWindow::openFile(){QString p=QFileDialog::getOpenFileName(this,"Open source",m_projectRoot,"Web files (*.html *.htm *.css *.js *.mjs *.cjs *.json *.php *.txt *.svg *.xml *.md);;All files (*)");if(p.isEmpty())return;for(int i=0;i<m_tabs->count();++i){auto*e=qobject_cast<CodeEditor*>(m_tabs->widget(i));if(e&&m_paths.value(e)==p){m_tabs->setCurrentIndex(i);showFileInExplorer(p);return;}}QFile f(p);if(!f.open(QIODevice::ReadOnly|QIODevice::Text)){QMessageBox::warning(this,"Webcode",f.errorString());return;}addEditor(p,QString::fromUtf8(f.readAll()));showFileInExplorer(p);}
void MainWindow::saveEditor(CodeEditor*e,const QString&p){if(!e||p.isEmpty())return;QSaveFile f(p);if(!f.open(QIODevice::WriteOnly|QIODevice::Text)){QMessageBox::warning(this,"Webcode",f.errorString());return;}f.write(e->toPlainText().toUtf8());if(!f.commit()){QMessageBox::warning(this,"Webcode",f.errorString());return;}m_paths[e]=p;e->document()->setModified(false);int i=m_tabs->indexOf(e);if(i>=0)m_tabs->setTabText(i,QFileInfo(p).fileName());}
void MainWindow::saveFile(){auto*e=editor();if(!e)return;QString p=m_paths.value(e);if(p.isEmpty())p=QFileDialog::getSaveFileName(this,"Save source",m_projectRoot+"/index.html","Web files (*.html *.htm *.css *.js *.php *.json *.txt);;All files (*)");if(!p.isEmpty()){saveEditor(e,p);m_status->setText("Saved");}}
void MainWindow::saveAll(){for(int i=0;i<m_tabs->count();++i){auto*e=qobject_cast<CodeEditor*>(m_tabs->widget(i));if(e&&e->document()->isModified()){m_tabs->setCurrentIndex(i);if(m_paths.value(e).isEmpty())saveFile();else saveEditor(e,m_paths.value(e));}}}
void MainWindow::renderPreviewView(QWebEngineView *view, const QString &html, const QUrl &baseUrl,
                                     const QString &injectedSource, const QString &extension)
{
    if (!view) return;

    QMetaObject::Connection *connection =
        view == m_preview ? &m_previewLoadConnection : &m_fullscreenLoadConnection;
    QObject::disconnect(*connection);

    const bool injectCss = extension == "css";
    const bool injectJs = extension == "js" || extension == "mjs" || extension == "cjs";
    const QString encoded = QString::fromLatin1(injectedSource.toUtf8().toBase64());

    if (injectCss || injectJs) {
        *connection = connect(view, &QWebEngineView::loadFinished, this,
            [this, view, encoded, injectCss](bool ok) {
                if (!ok || !view) return;
                const QString script = injectCss
                    ? QString("(()=>{const s=document.createElement('style');s.textContent=decodeURIComponent(escape(atob('%1')));document.head.appendChild(s);})();").arg(encoded)
                    : QString("(()=>{const s=document.createElement('script');s.textContent=decodeURIComponent(escape(atob('%1')));(document.body||document.documentElement).appendChild(s);})();").arg(encoded);
                view->page()->runJavaScript(script);
                if (view == m_preview)
                    m_status->setText(injectCss ? "CSS applied to project preview" : "JavaScript executed in project preview");
            });
    }

    view->setHtml(html, baseUrl);
}

void MainWindow::runPreview()
{
    CodeEditor *e = editor();
    if (!e) return;

    QString path = m_paths.value(e);
    if (!path.isEmpty() && e->document()->isModified())
        saveEditor(e, path);

    const QString source = e->toPlainText();
    QString extension = QFileInfo(path).suffix().toLower();
    if (extension.isEmpty()) extension = "html";

    if (extension == "php") {
        if (path.isEmpty()) {
            QMessageBox::information(this, "PHP preview", "Save the PHP file first.");
            return;
        }
        auto *proc = new QProcess(this);
        proc->setWorkingDirectory(QFileInfo(path).absolutePath());
        connect(proc, &QProcess::readyReadStandardError, this, [this, proc] {
            appendConsole(QString::fromLocal8Bit(proc->readAllStandardError()), "error");
        });
        connect(proc, qOverload<int, QProcess::ExitStatus>(&QProcess::finished), this,
            [this, proc](int code, QProcess::ExitStatus status) {
                const QByteArray output = proc->readAllStandardOutput();
                if (status == QProcess::NormalExit && code == 0) {
                    QString html = QString::fromUtf8(output);
                    if (!html.contains("<html", Qt::CaseInsensitive) &&
                        !html.contains("<!doctype", Qt::CaseInsensitive))
                        html = "<!doctype html><html><head><meta charset=\"utf-8\"></head><body>" + html + "</body></html>";
                    const QUrl base = QUrl::fromLocalFile(proc->workingDirectory() + "/");
                    renderPreviewView(m_preview, html, base, {}, "html");
                    if (m_fullscreenPreview)
                        renderPreviewView(m_fullscreenPreview, html, base, {}, "html");
                    m_status->setText("PHP page rendered");
                } else {
                    const QString errorHtml = "<html><body><h2>PHP execution failed</h2><p>See developer console.</p></body></html>";
                    renderPreviewView(m_preview, errorHtml, {}, {}, "html");
                    if (m_fullscreenPreview) renderPreviewView(m_fullscreenPreview, errorHtml, {}, {}, "html");
                    appendConsole("PHP exited with code " + QString::number(code), "error");
                }
                proc->deleteLater();
            });
        proc->start("php", {path});
        if (!proc->waitForStarted(1500)) {
            appendConsole("PHP not found. Install PHP and add php.exe to PATH.", "error");
            const QString errorHtml = "<html><body><h2>PHP runtime not found</h2><p>Install PHP and add it to PATH.</p></body></html>";
            renderPreviewView(m_preview, errorHtml, {}, {}, "html");
            if (m_fullscreenPreview) renderPreviewView(m_fullscreenPreview, errorHtml, {}, {}, "html");
            proc->deleteLater();
        }
        m_lastPreviewContent = source;
        return;
    }

    QString html;
    QUrl baseUrl;
    QString projectFolder;

    if (extension == "html" || extension == "htm") {
        if (!path.isEmpty()) {
            projectFolder = QFileInfo(path).absolutePath();
            html = source;
        } else {
            projectFolder = !m_projectRoot.isEmpty() ? m_projectRoot : QDir::homePath();
            html = source;
        }
    } else {
        if (!path.isEmpty()) projectFolder = QFileInfo(path).absolutePath();
        else projectFolder = m_projectRoot;

        QStringList candidates;
        if (!projectFolder.isEmpty()) {
            candidates << QDir(projectFolder).filePath("index.html")
                       << QDir(projectFolder).filePath("index.htm");
        }
        if (!m_projectRoot.isEmpty() && m_projectRoot != projectFolder) {
            candidates << QDir(m_projectRoot).filePath("index.html")
                       << QDir(m_projectRoot).filePath("index.htm");
        }

        QString htmlPath;
        for (const QString &candidate : candidates) {
            if (QFileInfo::exists(candidate)) { htmlPath = candidate; break; }
        }

        if (!htmlPath.isEmpty()) {
            QFile page(htmlPath);
            if (page.open(QIODevice::ReadOnly | QIODevice::Text))
                html = QString::fromUtf8(page.readAll());
            projectFolder = QFileInfo(htmlPath).absolutePath();
        } else {
            html = "<!doctype html><html><head><meta charset=\"utf-8\"><meta name=\"viewport\" content=\"width=device-width,initial-scale=1\"></head><body><h1>Webcode preview</h1><p>Open or create index.html in this project folder to preview the website.</p></body></html>";
        }
    }

    if (!projectFolder.isEmpty())
        baseUrl = QUrl::fromLocalFile(QDir(projectFolder).absolutePath() + "/");

    if (html.isEmpty())
        html = "<!doctype html><html><head><meta charset=\"utf-8\"></head><body><h1>Unable to load preview</h1><p>Could not read the selected HTML file.</p></body></html>";

    renderPreviewView(m_preview, html, baseUrl, source, extension);
    if (m_fullscreenPreview)
        renderPreviewView(m_fullscreenPreview, html, baseUrl, source, extension);

    m_lastPreviewContent = source;
    m_status->setText(extension == "css" ? "Applying CSS to project preview…" :
                       (extension == "js" || extension == "mjs" || extension == "cjs")
                           ? "Running JavaScript in project preview" : "HTML project preview running");
}

void MainWindow::showFullscreenPreview()
{
    if (!m_previewWindow) {
        auto *dialog = new QDialog(this);
        dialog->setWindowTitle("Webcode — Full-screen preview");
        dialog->setWindowFlags(Qt::Window);
        dialog->setStyleSheet("QDialog{background:#101522;color:#e7edff;}QToolBar{background:#171f31;border:0;}QToolButton{padding:8px 14px;color:#e7edff;}QToolButton:hover{background:#293957;border-radius:5px;}");
        auto *layout = new QVBoxLayout(dialog);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);

        auto *toolbar = new QToolBar("Full-screen preview", dialog);
        auto *exit = toolbar->addAction("⤢ Exit full screen");
        connect(exit, &QAction::triggered, dialog, &QDialog::showNormal);
        auto *refresh = toolbar->addAction("↻ Refresh");
        connect(refresh, &QAction::triggered, this, [this] { runPreview(); });

        auto *view = new QWebEngineView(dialog);
        view->settings()->setAttribute(QWebEngineSettings::JavascriptEnabled, true);
        view->settings()->setAttribute(QWebEngineSettings::LocalContentCanAccessFileUrls, true);
        view->settings()->setAttribute(QWebEngineSettings::LocalContentCanAccessRemoteUrls, true);
        layout->addWidget(toolbar);
        layout->addWidget(view, 1);
        m_previewWindow = dialog;
        m_fullscreenPreview = view;
        connect(dialog, &QObject::destroyed, this, [this] {
            m_previewWindow = nullptr;
            m_fullscreenPreview = nullptr;
        });
    }

    // The full-screen view is rendered from the same source, base folder and injected
    // CSS/JS as the mini preview. Do not copy only the URL: setHtml() uses an internal
    // document URL and copying it can lose the local project base path.
    runPreview();
    m_previewWindow->showFullScreen();
    if (m_fullscreenPreview) m_fullscreenPreview->setFocus();
}
void MainWindow::appendConsole(const QString&s,const QString&k){QTextCursor cursor=m_console->textCursor();cursor.movePosition(QTextCursor::End);QTextCharFormat fmt;fmt.setForeground(QColor(k=="error"?"#ff7777":k=="warning"?"#ffc777":"#a9c5e8"));cursor.insertText(s+"\\n",fmt);m_console->setTextCursor(cursor);}
void MainWindow::runRuntime(const QString&program){auto*e=editor();if(!e)return;QString p=m_paths.value(e);if(p.isEmpty()){QMessageBox::information(this,"Webcode","Save this source file first.");saveFile();p=m_paths.value(e);if(p.isEmpty())return;}saveEditor(e,p);auto*proc=new QProcess(this);connect(proc,&QProcess::readyReadStandardOutput,this,[this,proc]{appendConsole(QString::fromLocal8Bit(proc->readAllStandardOutput()));});connect(proc,&QProcess::readyReadStandardError,this,[this,proc]{appendConsole(QString::fromLocal8Bit(proc->readAllStandardError()),"error");});connect(proc,qOverload<int,QProcess::ExitStatus>(&QProcess::finished),this,[this,proc,program](int c,QProcess::ExitStatus){appendConsole(program+" exited: "+QString::number(c));proc->deleteLater();});QString executable=program;if(program=="node"){QString bundled=QCoreApplication::applicationDirPath()+"/runtime/node.exe";if(QFileInfo::exists(bundled))executable=bundled;}proc->start(executable,{p});if(!proc->waitForStarted(1500)){appendConsole(program+" not found. Install it and add it to PATH.","error");proc->deleteLater();}}
void MainWindow::findText(){if(!editor())return;bool ok=false;QString s=QInputDialog::getText(this,"Find","Text:",QLineEdit::Normal,{},&ok);if(!ok||s.isEmpty())return;if(!editor()->find(s)){QTextCursor c=editor()->textCursor();c.movePosition(QTextCursor::Start);editor()->setTextCursor(c);if(!editor()->find(s))QMessageBox::information(this,"Find","No match found.");}}
void MainWindow::replaceText(){if(!editor())return;bool ok=false;QString a=QInputDialog::getText(this,"Replace","Find:",QLineEdit::Normal,{},&ok);if(!ok||a.isEmpty())return;QString b=QInputDialog::getText(this,"Replace","Replace with:",QLineEdit::Normal,{},&ok);if(!ok)return;QString all=editor()->toPlainText();int n=all.count(a);all.replace(a,b);editor()->setPlainText(all);m_status->setText(QString("%1 replacement(s)").arg(n));}
void MainWindow::goToLine(){if(!editor())return;bool ok=false;int n=QInputDialog::getInt(this,"Go to line","Line:",1,1,editor()->blockCount(),1,&ok);if(ok){QTextCursor c=editor()->textCursor();c.movePosition(QTextCursor::Start);c.movePosition(QTextCursor::Down,QTextCursor::MoveAnchor,n-1);editor()->setTextCursor(c);editor()->setFocus();}}
void MainWindow::closeTab(int i){QWidget*w=m_tabs->widget(i);auto*e=qobject_cast<CodeEditor*>(w);if(e&&e->document()->isModified()){auto r=QMessageBox::question(this,"Unsaved changes","Save changes to "+m_tabs->tabText(i)+"?",QMessageBox::Save|QMessageBox::Discard|QMessageBox::Cancel);if(r==QMessageBox::Cancel)return;if(r==QMessageBox::Save){m_tabs->setCurrentIndex(i);saveFile();if(e->document()->isModified())return;}}m_paths.remove(e);m_tabs->removeTab(i);w->deleteLater();if(!m_tabs->count())createNewFile();}
void MainWindow::openFromTree(const QModelIndex&i){if(m_fs->isDir(i))return;QString p=m_fs->filePath(i);for(int n=0;n<m_tabs->count();++n){auto*e=qobject_cast<CodeEditor*>(m_tabs->widget(n));if(e&&m_paths.value(e)==p){m_tabs->setCurrentIndex(n);showFileInExplorer(p);return;}}QFile f(p);if(f.open(QIODevice::ReadOnly|QIODevice::Text)){addEditor(p,QString::fromUtf8(f.readAll()));showFileInExplorer(p);}}
