#include "codeeditor.h"
#include <QCompleter>
#include <QAbstractItemView>
#include <QColor>
#include <QFont>
#include <QFontInfo>
#include <QKeyEvent>
#include <QPaintEvent>
#include <QPainter>
#include <QRegularExpression>
#include <QScrollBar>
#include <QSyntaxHighlighter>
#include <QTextBlock>
#include <QTextCharFormat>
#include <QTextDocument>
#include <QTextFormat>
#include <QTextEdit>
#include <QSettings>
#include <QStringListModel>
class LineNumberArea final:public QWidget{public:explicit LineNumberArea(CodeEditor*e):QWidget(e),editor(e){} QSize sizeHint()const override{return QSize(editor->lineNumberAreaWidth(),0);}protected:void paintEvent(QPaintEvent*e)override{editor->lineNumberAreaPaintEvent(e);}private:CodeEditor*editor;};
class WebHighlighter final:public QSyntaxHighlighter{
public:explicit WebHighlighter(QTextDocument*d):QSyntaxHighlighter(d){auto f=[](QString c,bool b=false){QTextCharFormat x;x.setForeground(QColor(c));if(b)x.setFontWeight(QFont::DemiBold);return x;};tag=f("#62d6ff",true);attr=f("#b69cff");str=f("#a6e3a1");comment=f("#718096");comment.setFontItalic(true);kw=f("#ff8bd1",true);num=f("#ffc777");selector=f("#f6c177",true);}
void setLanguage(QString l){lang=l.toLower();rehighlight();}
protected:void highlightBlock(const QString&t)override{if(lang=="html"||lang=="htm"||lang=="xml"||lang=="svg"){apply(t,R"(<\/?[A-Za-z][^>]*>)",tag);apply(t,R"([A-Za-z-]+(?=\s*=))",attr);apply(t,R"("([^"\\]|\\.)*"|'([^'\\]|\\.)*')",str);apply(t,R"(<!--.*?-->)",comment);}else if(lang=="css"){apply(t,R"(/\*.*?\*/)",comment);apply(t,R"([.#]?[A-Za-z_-][\w-]*(?=\s*\{))",selector);apply(t,R"([A-Za-z-]+(?=\s*:))",attr);apply(t,R"("([^"\\]|\\.)*"|'([^'\\]|\\.)*')",str);}else{apply(t,R"(//[^\n]*|/\*.*?\*/|<!--.*?-->)",comment);apply(t,R"(["']([^"'\\]|\\.)*["'])",str);apply(t,R"(\b(const|let|var|function|return|if|else|for|while|class|new|this|true|false|null|undefined|async|await|import|export|from|default|try|catch|throw|switch|case|break|continue|extends|public|private|static|echo|foreach|as|namespace|use)\b)",kw);}apply(t,R"(\b[0-9]+(\.[0-9]+)?\b)",num);
QRegularExpression colors(R"((#[0-9A-Fa-f]{3,8}\b|\b(?:aliceblue|antiquewhite|aqua|aquamarine|azure|beige|bisque|black|blanchedalmond|blue|blueviolet|brown|burlywood|cadetblue|chartreuse|chocolate|coral|cornflowerblue|cornsilk|crimson|cyan|darkblue|darkcyan|darkgoldenrod|darkgray|darkgreen|darkgrey|darkkhaki|darkmagenta|darkolivegreen|darkorange|darkorchid|darkred|darksalmon|darkseagreen|darkslateblue|darkslategray|darkslategrey|darkturquoise|darkviolet|deeppink|deepskyblue|dimgray|dimgrey|dodgerblue|firebrick|floralwhite|forestgreen|fuchsia|gainsboro|ghostwhite|gold|goldenrod|gray|green|greenyellow|grey|honeydew|hotpink|indianred|indigo|ivory|khaki|lavender|lavenderblush|lawngreen|lemonchiffon|lightblue|lightcoral|lightcyan|lightgoldenrodyellow|lightgray|lightgreen|lightgrey|lightpink|lightsalmon|lightseagreen|lightskyblue|lightslategray|lightslategrey|lightsteelblue|lightyellow|lime|limegreen|linen|magenta|maroon|mediumaquamarine|mediumblue|mediumorchid|mediumpurple|mediumseagreen|mediumslateblue|mediumspringgreen|mediumturquoise|mediumvioletred|midnightblue|mintcream|mistyrose|moccasin|navajowhite|navy|oldlace|olive|olivedrab|orange|orangered|orchid|palegoldenrod|palegreen|paleturquoise|palevioletred|papayawhip|peachpuff|peru|pink|plum|powderblue|purple|rebeccapurple|red|rosybrown|royalblue|saddlebrown|salmon|sandybrown|seagreen|seashell| sienna|silver|skyblue|slateblue|slategray|slategrey|snow|springgreen|steelblue|tan|teal|thistle|tomato|turquoise|violet|wheat|white|whitesmoke|yellow|yellowgreen)\b)",QRegularExpression::CaseInsensitiveOption);
auto colorIt=colors.globalMatch(t);
while(colorIt.hasNext()){
 auto match=colorIt.next(); QString token=match.captured(1).trimmed();
 QColor color(token);
 if(!color.isValid())continue;
 QTextCharFormat preview; QColor tint=color; tint.setAlpha(48);
 preview.setBackground(tint); preview.setUnderlineStyle(QTextCharFormat::SingleUnderline);
 preview.setUnderlineColor(color); setFormat(match.capturedStart(1),match.capturedLength(1),preview);
}}
private:void apply(const QString&t,const QString&p,const QTextCharFormat&f){auto it=QRegularExpression(p).globalMatch(t);while(it.hasNext()){auto m=it.next();setFormat(m.capturedStart(),m.capturedLength(),f);}}QString lang="html";QTextCharFormat tag,attr,str,comment,kw,num,selector;
};
CodeEditor::CodeEditor(QWidget*p):QPlainTextEdit(p){QFont mono("Cascadia Code");if(!QFontInfo(mono).exactMatch())mono.setFamily("Consolas");mono.setStyleHint(QFont::Monospace);mono.setPointSize(10);setFont(mono);setTabStopDistance(4*fontMetrics().horizontalAdvance(' '));setLineWrapMode(QPlainTextEdit::NoWrap);setPlaceholderText("HTML / CSS / JavaScript / PHP");m_lineNumberArea=new LineNumberArea(this);connect(this,&QPlainTextEdit::blockCountChanged,this,&CodeEditor::updateLineNumberAreaWidth);connect(this,&QPlainTextEdit::updateRequest,this,&CodeEditor::updateLineNumberArea);updateLineNumberAreaWidth(0);m_highlighter=new WebHighlighter(document());QStringList words={"html","head","body","div","span","main","section","article","aside","header","footer","nav","script","style","link","meta","title","a","abbr","address","area","audio","b","base","blockquote","br","button","canvas","caption","code","col","data","datalist","dd","details","dialog","dl","dt","em","embed","fieldset","figure","figcaption","form","h1","h2","h3","h4","h5","h6","hr","i","iframe","img","input","ins","kbd","label","legend","li","map","mark","menu","meter","noscript","object","ol","option","output","p","picture","pre","progress","q","ruby","s","select","small","source","strong","sub","summary","sup","table","tbody","td","template","textarea","tfoot","th","thead","time","tr","track","u","ul","var","video","wbr","svg","g","path","circle","ellipse","line","polyline","polygon","rect","text","defs","use","math","mi","mn","mo","class","id","src","href","alt","type","name","value","placeholder","for","style","rel","target","width","height","display","position","flex","grid","color","background","background-color","margin","padding","border","border-radius","font-size","font-family","justify-content","align-items","gap","transform","transition","opacity","overflow","const","let","var","function","return","document","window","console","querySelector","querySelectorAll","getElementById","addEventListener","removeEventListener","classList","innerHTML","textContent","appendChild","setTimeout","setInterval","fetch","async","await","import","export","echo","foreach"};QSettings completionSettings("GENI_OS","Webcode");
QStringList learned=completionSettings.value("editor/learnedWords").toStringList();
for(const QString &word:learned) if(!words.contains(word,Qt::CaseInsensitive)) words.append(word);
m_dictionary=words;
m_completer=new QCompleter(m_dictionary,this);m_completer->setWidget(this);m_completer->setCaseSensitivity(Qt::CaseInsensitive);m_completer->setCompletionMode(QCompleter::PopupCompletion);connect(m_completer,qOverload<const QString&>(&QCompleter::activated),this,[this](const QString&completion){
 QTextCursor cursor=textCursor();
 if(m_tagCompletion){
  const QString line=cursor.block().text(); const int pos=cursor.positionInBlock();
  const int opening=line.lastIndexOf('<',pos-1);
  if(opening>=0){cursor.movePosition(QTextCursor::Left,QTextCursor::KeepAnchor,pos-opening-1);cursor.insertText(completion+">");setTextCursor(cursor);}
  m_tagCompletion=false; return;
 }
 QString line=cursor.block().text(); int start=cursor.positionInBlock();
 while(start>0&&(line.at(start-1).isLetterOrNumber()||line.at(start-1)=='_'||line.at(start-1)=='-')) --start;
 cursor.movePosition(QTextCursor::Left,QTextCursor::KeepAnchor,cursor.positionInBlock()-start);
 cursor.insertText(completion); setTextCursor(cursor);
});setStyleSheet("QPlainTextEdit{background:#101522;color:#e7edff;border:0;selection-background-color:#294b70;}");connect(this,&QPlainTextEdit::cursorPositionChanged,this,[this]{QList<QTextEdit::ExtraSelection>s;QTextEdit::ExtraSelection x;x.format.setBackground(QColor("#1b2940"));x.format.setProperty(QTextFormat::FullWidthSelection,true);x.cursor=textCursor();x.cursor.clearSelection();s<<x;setExtraSelections(s);});}
void CodeEditor::setLanguage(const QString&l){m_language=l.toLower();if(auto*h=dynamic_cast<WebHighlighter*>(m_highlighter))h->setLanguage(m_language);}
int CodeEditor::lineNumberAreaWidth()const{int d=1,n=qMax(1,blockCount());while(n>=10){n/=10;++d;}return 14+fontMetrics().horizontalAdvance('9')*d;}
void CodeEditor::updateLineNumberAreaWidth(int){setViewportMargins(lineNumberAreaWidth(),0,0,0);}
void CodeEditor::updateLineNumberArea(const QRect&r,int dy){if(dy)m_lineNumberArea->scroll(0,dy);else m_lineNumberArea->update(0,r.y(),m_lineNumberArea->width(),r.height());if(r.contains(viewport()->rect()))updateLineNumberAreaWidth(0);}
void CodeEditor::resizeEvent(QResizeEvent*e){QPlainTextEdit::resizeEvent(e);QRect r=contentsRect();m_lineNumberArea->setGeometry(QRect(r.left(),r.top(),lineNumberAreaWidth(),r.height()));}
void CodeEditor::lineNumberAreaPaintEvent(QPaintEvent*e){QPainter p(m_lineNumberArea);p.fillRect(e->rect(),QColor("#151d2b"));QTextBlock b=firstVisibleBlock();int n=b.blockNumber(),top=qRound(blockBoundingGeometry(b).translated(contentOffset()).top()),bottom=top+qRound(blockBoundingRect(b).height());while(b.isValid()&&top<=e->rect().bottom()){if(b.isVisible()&&bottom>=e->rect().top()){p.setPen(QColor("#7186a8"));p.drawText(0,top,m_lineNumberArea->width()-7,fontMetrics().height(),Qt::AlignRight,QString::number(n+1));}b=b.next();top=bottom;bottom=top+qRound(blockBoundingRect(b).height());++n;}}
void CodeEditor::rememberWord(const QString &word) {
 static const QRegularExpression valid(R"(^[A-Za-z_$][A-Za-z0-9_$-]{2,63}$)");
 if(!valid.match(word).hasMatch()||m_dictionary.contains(word,Qt::CaseInsensitive)) return;
 QSettings settings("GENI_OS","Webcode");
 QStringList learned=settings.value("editor/learnedWords").toStringList();
 learned.append(word);
 while(learned.size()>500) learned.removeFirst();
 settings.setValue("editor/learnedWords",learned);
 m_dictionary.append(word);
 m_completer->setModel(new QStringListModel(m_dictionary,m_completer));
}
QString CodeEditor::matchingOpenTag() const {
    QString source=toPlainText().left(textCursor().position());
    source.remove(QRegularExpression(R"(<!--.*?-->)",QRegularExpression::DotMatchesEverythingOption));
    static const QRegularExpression re(R"(<\s*(/?)\s*([A-Za-z][A-Za-z0-9:._-]*)\b[^>]*>)");
    static const QStringList empty={"area","base","br","col","embed","hr","img","input","link","meta","param","source","track","wbr"};
    QStringList stack;
    auto it=re.globalMatch(source);
    while(it.hasNext()) {
        const auto match=it.next();
        const QString name=match.captured(2);
        if(!match.captured(1).isEmpty()) {
            for(int i=stack.size()-1;i>=0;--i) {
                if(stack.at(i).compare(name,Qt::CaseInsensitive)==0) { stack.remove(i,stack.size()-i); break; }
            }
        } else if(!match.captured().trimmed().endsWith("/>") && !empty.contains(name.toLower())) {
            stack.append(name);
        }
    }
    return stack.isEmpty()?QString():stack.constLast();
}
void CodeEditor::keyPressEvent(QKeyEvent *e) {
    if (m_completer->popup()->isVisible()) {
        if (e->key()==Qt::Key_Enter || e->key()==Qt::Key_Return || e->key()==Qt::Key_Tab) { e->ignore(); return; }
        if (e->key()==Qt::Key_Escape) { m_completer->popup()->hide(); return; }
    }
    if (e->key()==Qt::Key_Tab && !e->modifiers()) { insertPlainText("    "); return; }
    if (e->key()==Qt::Key_Return && !e->modifiers()) {
        QString line=textCursor().block().text(); int indent=0;
        while(indent<line.size() && line.at(indent).isSpace()) ++indent;
        QPlainTextEdit::keyPressEvent(e);
        if(indent) insertPlainText(QString(indent,' '));
        return;
    }
    if (e->key()==Qt::Key_Space && e->modifiers().testFlag(Qt::ControlModifier)) {
        QString line=textCursor().block().text().left(textCursor().positionInBlock());
        int i=line.size();
        while(i>0 && (line.at(i-1).isLetterOrNumber() || line.at(i-1)=='_' || line.at(i-1)=='-')) --i;
        m_tagCompletion=false; m_completer->setCompletionPrefix(line.mid(i)); m_completer->complete(cursorRect()); return;
    }

    const QString typed=e->text();
    QPlainTextEdit::keyPressEvent(e);

    if (!typed.isEmpty() && !typed.at(0).isLetterOrNumber() && typed.at(0)!='_' && typed.at(0)!='$') {
        QString line=textCursor().block().text(); int i=textCursor().positionInBlock()-1;
        while(i>=0 && (line.at(i).isLetterOrNumber() || line.at(i)=='_' || line.at(i)=='$' || line.at(i)=='-')) --i;
        rememberWord(line.mid(i+1,textCursor().positionInBlock()-i-1));
    }

    // A typed "</" is completed immediately with the nearest unmatched opening tag.
    if (typed=="/" && textCursor().position()>=2 &&
        toPlainText().left(textCursor().position()).endsWith("</")) {
        const QString tag=matchingOpenTag();
        if(!tag.isEmpty()) { insertPlainText(tag+">"); m_completer->popup()->hide(); m_tagCompletion=false; return; }
    }

    if (typed=="<") {
        m_tagCompletion=true;
        m_completer->setCompletionPrefix(QString());
        m_completer->complete(cursorRect());
        return;
    }

    const QString line=textCursor().block().text();
    const int cursorPos=textCursor().positionInBlock();
    const int open=line.lastIndexOf('<',cursorPos-1);
    const bool insideTag=(open>=0 && !line.mid(open,cursorPos-open).contains('>'));
    if (insideTag && !line.mid(open,cursorPos-open).startsWith("</") &&
        !typed.isEmpty() && (typed.at(0).isLetterOrNumber() || typed.at(0)=='-' || typed.at(0)=='_')) {
        m_tagCompletion=true;
        m_completer->setCompletionPrefix(line.mid(open+1,cursorPos-open-1));
        if(m_completer->completionCount()>0) m_completer->complete(cursorRect());
        else m_completer->popup()->hide();
        return;
    }

    if (!typed.isEmpty() && (typed.at(0).isLetterOrNumber() || typed.at(0)=='_' || typed.at(0)=='-')) {
        int i=cursorPos;
        while(i>0 && (line.at(i-1).isLetterOrNumber() || line.at(i-1)=='_' || line.at(i-1)=='-')) --i;
        const QString prefix=line.mid(i,cursorPos-i);
        m_tagCompletion=false;
        if(prefix.size()>=2) {
            m_completer->setCompletionPrefix(prefix);
            if(m_completer->completionCount()>0) m_completer->complete(cursorRect());
            else m_completer->popup()->hide();
        } else m_completer->popup()->hide();
    } else if(typed!="<" && e->key()!=Qt::Key_Control) {
        m_completer->popup()->hide(); m_tagCompletion=false;
    }
}
