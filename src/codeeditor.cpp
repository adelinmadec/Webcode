#include "codeeditor.h"

#include <QColor>
#include <QFont>
#include <QKeyEvent>
#include <QRegularExpression>
#include <QSyntaxHighlighter>
#include <QTextCharFormat>
#include <QTextDocument>

namespace {
class WebHighlighter final : public QSyntaxHighlighter
{
public:
    explicit WebHighlighter(QTextDocument *document) : QSyntaxHighlighter(document)
    {
        QTextCharFormat tag; tag.setForeground(QColor("#62d6ff")); tag.setFontWeight(QFont::DemiBold);
        QTextCharFormat attr; attr.setForeground(QColor("#b69cff"));
        QTextCharFormat string; string.setForeground(QColor("#a6e3a1"));
        QTextCharFormat comment; comment.setForeground(QColor("#718096")); comment.setFontItalic(true);
        QTextCharFormat keyword; keyword.setForeground(QColor("#ff8bd1")); keyword.setFontWeight(QFont::DemiBold);
        QTextCharFormat number; number.setForeground(QColor("#ffc777"));
        rules = {
            {QRegularExpression(R"(<\/?[A-Za-z][^>]*>)"), tag},
            {QRegularExpression(R"([A-Za-z-]+(?=\s*=))"), attr},
            {QRegularExpression(R"("([^"\\]|\\.)*"|'([^'\\]|\\.)*')"), string},
            {QRegularExpression(R"(<!--.*?-->)"), comment},
            {QRegularExpression(R"(/\*.*?\*/|//[^\n]*)"), comment},
            {QRegularExpression(R"(\b(const|let|var|function|return|if|else|for|while|class|new|this|true|false|null|async|await)\b)"), keyword},
            {QRegularExpression(R"(\b[0-9]+(\.[0-9]+)?\b)"), number}
        };
    }

protected:
    void highlightBlock(const QString &text) override
    {
        for (const auto &rule : rules) {
            auto it = rule.first.globalMatch(text);
            while (it.hasNext()) {
                const auto match = it.next();
                setFormat(match.capturedStart(), match.capturedLength(), rule.second);
            }
        }
    }
private:
    QList<QPair<QRegularExpression, QTextCharFormat>> rules;
};
}

CodeEditor::CodeEditor(QWidget *parent) : QPlainTextEdit(parent)
{
    QFont mono("Cascadia Code");
    if (!mono.exactMatch()) mono.setFamily("Consolas");
    mono.setStyleHint(QFont::Monospace);
    mono.setPointSize(11);
    setFont(mono);
    setTabStopDistance(4 * fontMetrics().horizontalAdvance(' '));
    setLineWrapMode(QPlainTextEdit::NoWrap);
    setPlaceholderText("Start writing HTML, CSS or JavaScript...");
    set_highlighter:
    m_highlighter = new WebHighlighter(document());
}

void CodeEditor::setLanguage(const QString &)
{
    // The first milestone shares a lightweight web-language highlighter.
}

void CodeEditor::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Tab && !event->modifiers()) {
        insertPlainText("    ");
        return;
    }
    if (event->key() == Qt::Key_Return && !event->modifiers()) {
        const QString line = textCursor().block().text();
        int indent = 0;
        while (indent < line.size() && line.at(indent).isSpace()) ++indent;
        QPlainTextEdit::keyPressEvent(event);
        if (indent > 0) insertPlainText(QString(indent, ' '));
        return;
    }
    QPlainTextEdit::keyPressEvent(event);
}
