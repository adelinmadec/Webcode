#pragma once
#include <QDialog>
class QListWidget;
class QLabel;
class QPlainTextEdit;
class QPushButton;
class LearnDialog final : public QDialog {
    Q_OBJECT
public:
    explicit LearnDialog(QWidget *parent = nullptr);
private:
    void rebuildLessons();
    void showLesson(int index);
    QListWidget *m_topics = nullptr;
    QLabel *m_creator = nullptr;
    QLabel *m_title = nullptr;
    QLabel *m_explanation = nullptr;
    QPlainTextEdit *m_code = nullptr;
    QPushButton *m_language = nullptr;
    QPushButton *m_copy = nullptr;
    bool m_malagasy = false;
};
