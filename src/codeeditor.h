#pragma once

#include <QPlainTextEdit>

class QSyntaxHighlighter;

class CodeEditor final : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit CodeEditor(QWidget *parent = nullptr);
    void setLanguage(const QString &language);

protected:
    void keyPressEvent(QKeyEvent *event) override;

private:
    QSyntaxHighlighter *m_highlighter = nullptr;
};
