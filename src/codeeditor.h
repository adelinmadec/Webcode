#pragma once
#include <QPlainTextEdit>
#include <QStringList>
class QSyntaxHighlighter; class QCompleter; class QWidget; class QPaintEvent;
class CodeEditor final : public QPlainTextEdit {
 Q_OBJECT
public: explicit CodeEditor(QWidget *parent=nullptr); void setLanguage(const QString&); int lineNumberAreaWidth() const; void lineNumberAreaPaintEvent(QPaintEvent*);
protected: void keyPressEvent(QKeyEvent*) override; void resizeEvent(QResizeEvent*) override;
private slots: void updateLineNumberAreaWidth(int); void updateLineNumberArea(const QRect&,int);
private: QString matchingOpenTag() const; void rememberWord(const QString&); QStringList m_dictionary; bool m_tagCompletion=false; QWidget *m_lineNumberArea=nullptr; QSyntaxHighlighter *m_highlighter=nullptr; QCompleter *m_completer=nullptr; QString m_language="html";
};