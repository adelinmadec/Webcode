#include "learndialog.h"
#include <QClipboard>
#include <QApplication>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QListWidget>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QFrame>
#include <QMessageBox>
#include <QFontDatabase>

namespace {
struct Lesson { const char *frTitle; const char *mgTitle; const char *frText; const char *mgText; const char *code; };
const Lesson lessons[] = {
 { "1. Comprendre le Web", "1. Mahatakatra ny Web",
   "Un site web utilise généralement trois langages complémentaires : HTML décrit le contenu, CSS définit son apparence et JavaScript ajoute les interactions. PHP peut produire du HTML depuis le serveur. Commencez par créer un fichier index.html, puis reliez vos fichiers style.css et script.js.",
   "Matetika ny tranonkala dia mampiasa fiteny telo mifameno: HTML mamaritra ny votoaty, CSS mamaritra ny endrika, ary JavaScript manampy fifandraisana. PHP dia afaka mamorona HTML avy amin'ny serveur. Atombohy amin'ny index.html, ary ampifandraiso ny style.css sy script.js.",
   "<!-- index.html : fichier principal -->\n<!doctype html>\n<html lang=\"fr\">\n<head>\n  <meta charset=\"UTF-8\">\n  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n  <title>Mon premier site</title>\n  <link rel=\"stylesheet\" href=\"style.css\">\n</head>\n<body>\n  <h1>Bonjour le monde !</h1>\n  <script src=\"script.js\"></script>\n</body>\n</html>" },
 { "2. HTML : la structure", "2. HTML: ny rafitra",
   "HTML utilise des balises. Une balise ouvrante et une balise fermante entourent souvent le contenu. <h1> est un grand titre, <p> un paragraphe, <a> un lien, <img> une image et <button> un bouton. L'attribut href indique la destination d'un lien; src indique le fichier d'une image. Gardez une structure claire avec header, main et footer.",
   "Mampiasa balise ny HTML. Matetika ny balise fanokafana sy fanakatonana no manodidina ny votoaty. <h1> dia lohateny lehibe, <p> paragrafy, <a> rohy, <img> sary ary <button> bokotra. Ny href no toerana alehan'ny rohy; ny src no rakitra sary. Ampiasao header, main ary footer mba ho mazava ny rafitra.",
   "<header>\n  <h1>Ny tranokalako</h1>\n</header>\n<main>\n  <p>Ity no paragrafy voalohany.</p>\n  <a href=\"https://example.com\">Tsidiho ny tranonkala</a>\n  <img src=\"photo.jpg\" alt=\"Sary fanazavana\">\n  <button id=\"helloBtn\">Tsindrio aho</button>\n</main>\n<footer>© 2026</footer>" },
 { "3. CSS : le design", "3. CSS: ny endrika",
   "CSS sélectionne les éléments HTML puis leur applique des propriétés. Un sélecteur comme body cible la page; .carte cible class=\"carte\"; #titre cible id=\"titre\". Les propriétés fréquentes sont color, background, padding, margin, border, display et font-size. Testez une propriété à la fois.",
   "Ny CSS dia mifidy singa HTML ary manome endrika azy. Ny body dia mikendry ny pejy; ny .carte dia mikendry class=\"carte\"; ny #titre dia mikendry id=\"titre\". Anisan'ny toetra ampiasaina matetika ny color, background, padding, margin, border, display ary font-size. Andramo tsirairay ny fanovana.",
   "body {\n  margin: 0;\n  padding: 24px;\n  font-family: Arial, sans-serif;\n  background: #101522;\n  color: white;\n}\n.carte {\n  max-width: 500px;\n  padding: 20px;\n  border-radius: 14px;\n  background: #263651;\n}\n.bouton {\n  background: #32bde8;\n  color: #07111f;\n  padding: 10px 16px;\n  border: 0;\n  border-radius: 8px;\n}" },
 { "4. JavaScript : variables", "4. JavaScript: variables",
   "Une variable conserve une information. Utilisez const si la valeur ne sera pas réaffectée et let si elle doit changer. Les chaînes de caractères sont entre guillemets, les nombres sans guillemets et true/false sont des booléens. console.log() affiche une valeur dans la console de Webcode.",
   "Mitahiry vaovao ny variable. Ampiasao const raha tsy hovaina intsony ny sanda, ary let raha mety hiova. Atao anaty marika fanononana ny soratra, tsy asiana izany ny isa, ary true/false no sanda boolean. Ny console.log() dia mampiseho sanda ao amin'ny console Webcode.",
   "const nom = \"Adelin\";\nlet age = 20;\nconst estPret = true;\n\nage = age + 1;\nconsole.log(\"Bonjour \" + nom);\nconsole.log(\"Age :\", age);\nconsole.log(\"Pret ?\", estPret);" },
 { "5. Conditions et boucles", "5. Fepetra sy boucle",
   "Une condition permet de choisir une action. if vérifie une expression; else traite le cas contraire. Une boucle for répète une action un nombre connu de fois. Une boucle while continue tant que sa condition est vraie. Attention à modifier la condition pour éviter une boucle infinie.",
   "Ny condition dia mamela hisafidy hetsika. Ny if no manamarina fepetra; ny else no mikarakara ny tranga hafa. Ny boucle for dia mamerina hetsika imbetsaka. Ny while dia mitohy raha marina ny fepetra. Tandremo sao lasa boucle tsy misy farany.",
   "const note = 15;\nif (note >= 10) {\n  console.log(\"Réussi !\");\n} else {\n  console.log(\"À recommencer\");\n}\n\nfor (let i = 1; i <= 5; i++) {\n  console.log(\"Tour n°\", i);\n}" },
 { "6. Fonctions", "6. Fonction",
   "Une fonction regroupe des instructions dans un bloc réutilisable. Elle peut recevoir des paramètres et renvoyer un résultat avec return. Donnez-lui un nom clair et faites-lui réaliser une tâche précise. Appelez-la avec des parenthèses.",
   "Ny fonction dia manangona toromarika ao anaty vondrona azo ampiasaina indray. Afaka mandray paramètres izy ary mamerina valiny amin'ny return. Omeo anarana mazava izy ary asa iray mazava no ampanaovina azy. Antsoy amin'ny fononteny.",
   "function additionner(a, b) {\n  return a + b;\n}\n\nconst resultat = additionner(4, 6);\nconsole.log(resultat); // 10\n\nconst saluer = (nom) => {\n  return `Bonjour ${nom} !`;\n};\nconsole.log(saluer(\"Mira\"));" },
 { "7. DOM et événements", "7. DOM sy événements",
   "Le DOM est la représentation de la page HTML que JavaScript peut lire et modifier. document.querySelector() trouve un élément. addEventListener() écoute une action comme click. Vérifiez que l'identifiant HTML existe et placez le script après le contenu ou utilisez DOMContentLoaded.",
   "Ny DOM dia endriky ny pejy HTML azon'ny JavaScript vakina sy ovaina. Ny document.querySelector() dia mitady singa iray. Ny addEventListener() dia mihaino hetsika toy ny click. Hamarino fa misy ilay id ary apetraho aorian'ny votoaty ny script na ampiasao DOMContentLoaded.",
   "<button id=\"compteurBtn\">Cliquez</button>\n<p id=\"resultat\">0 clic</p>\n\n<script>\nlet total = 0;\nconst bouton = document.querySelector(\"#compteurBtn\");\nconst texte = document.querySelector(\"#resultat\");\nbouton.addEventListener(\"click\", () => {\n  total++;\n  texte.textContent = total + \" clic(s)\";\n});\n</script>" },
 { "8. Formulaires", "8. Formulaire",
   "Un formulaire recueille des données. Utilisez label pour expliquer le champ, input pour saisir une valeur et button pour envoyer. En JavaScript, écoutez submit, appelez preventDefault() pour empêcher le rechargement, puis lisez input.value. Vérifiez toujours les données avant de les utiliser.",
   "Manangona angona ny formulaire. Ampiasao label hanazavana ny saha, input hampidirana sanda ary button handefasana. Ao amin'ny JavaScript, henoy ny submit, ampiasao preventDefault() mba tsy hamerenana ny pejy, ary vakio ny input.value. Hamarino foana ny angona.",
   "<form id=\"monForm\">\n  <label for=\"prenom\">Votre prénom</label>\n  <input id=\"prenom\" required>\n  <button type=\"submit\">Envoyer</button>\n</form>\n<p id=\"message\"></p>\n<script>\ndocument.querySelector(\"#monForm\").addEventListener(\"submit\", (event) => {\n  event.preventDefault();\n  const prenom = document.querySelector(\"#prenom\").value.trim();\n  document.querySelector(\"#message\").textContent = \"Bonjour \" + prenom;\n});\n</script>" },
 { "9. Responsive / mobile", "9. Responsive / finday",
   "Un site responsive s'adapte aux petits et grands écrans. Ajoutez la balise viewport dans le head, utilisez des largeurs flexibles (%, max-width, fr) et une media query pour ajuster la mise en page. Testez l'aperçu à plusieurs tailles.",
   "Ny tranonkala responsive dia mifanaraka amin'ny efijery kely sy lehibe. Ampio viewport ao amin'ny head, ampiasao habe miovaova (%, max-width, fr) ary media query hanitsiana ny layout. Andramo amin'ny haben'ny efijery samihafa.",
   ".conteneur {\n  width: min(100% - 32px, 1000px);\n  margin-inline: auto;\n  display: grid;\n  grid-template-columns: repeat(2, 1fr);\n  gap: 16px;\n}\n@media (max-width: 600px) {\n  .conteneur {\n    grid-template-columns: 1fr;\n  }\n}" },
 { "10. JSON et données", "10. JSON sy angona",
   "JSON est un format texte pour échanger des données. Il utilise des paires clé/valeur, des accolades pour les objets et des crochets pour les listes. Les clés et les chaînes utilisent des guillemets doubles. JSON n'accepte ni commentaires ni virgule finale.",
   "JSON dia endrika soratra entina mifanakalo angona. Mampiasa clé/valeur izy, accolades ho an'ny objet ary crochets ho an'ny lisitra. Mila guillemets doubles ny clé sy ny soratra. Tsy eken'ny JSON ny commentaire na virgule farany.",
   "{\n  \"nom\": \"Mon projet\",\n  \"version\": \"1.0.0\",\n  \"actif\": true,\n  \"outils\": [\"HTML\", \"CSS\", \"JavaScript\" ]\n}\n\n// JavaScript : lire du JSON\nconst texte = '{\"score\": 42}';\nconst donnees = JSON.parse(texte);\nconsole.log(donnees.score);" },
 { "11. PHP : premiers pas", "11. PHP: fanombohana",
   "PHP s'exécute côté serveur. Le code PHP est placé entre <?php et ?>. Une variable commence par $, echo envoie du texte dans la réponse. htmlspecialchars() protège l'affichage d'un texte fourni par un utilisateur. Pour exécuter PHP, installez PHP et ajoutez php.exe au PATH de Windows.",
   "Ny PHP dia mandeha ao amin'ny serveur. Apetraka eo anelanelan'ny <?php sy ?> ny kaody. Manomboka amin'ny $ ny variable, ary ny echo no mandefa soratra. Ny htmlspecialchars() dia miaro ny fampisehoana soratra avy amin'ny mpampiasa. Mba hampandehanana PHP dia apetraho ny PHP ary ampidiro ao amin'ny PATH an'ny Windows ny php.exe.",
   "<?php\n$name = \"Adelin\";\n$project = \"Webcode\";\necho \"Bonjour \" . htmlspecialchars($name);\necho \" — bienvenue dans \" . htmlspecialchars($project);\n?>" },
 { "12. Déboguer et apprendre", "12. Mitady hadisoana sy mianatra",
   "Lisez le premier message d'erreur et son numéro de ligne. Vérifiez les parenthèses, accolades, guillemets et points-virgules. Utilisez console.log() pour examiner une valeur. Changez une seule chose à la fois, enregistrez avec Ctrl+S puis relancez l'aperçu avec F5. Copiez un exemple, collez-le dans un fichier adapté et modifiez-le progressivement.",
   "Vakio ny hafatra diso voalohany sy ny laharan'ny andalana. Hamarino ny fononteny, accolades, guillemets ary point-virgule. Ampiasao console.log() hijerena sanda. Ovay tsikelikely ny zavatra iray, tehirizo amin'ny Ctrl+S ary avereno ny aperçu amin'ny F5. Adikao ny ohatra, apetaho amin'ny rakitra mety ary ovay tsikelikely.",
   "// 1. Jereo ny sanda\nconst prix = 25;\nconsole.log(\"prix =\", prix);\n\n// 2. Hamarino ny valiny\nif (prix > 0) {\n  console.log(\"Prix valide\");\n}\n\n// Raccourcis Webcode :\n// Ctrl + S : enregistrer\n// F5 : aperçu / exécuter\n// Ctrl + F : rechercher\n// Ctrl + H : remplacer" }
};
}
LearnDialog::LearnDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Webcode — Académie du code");
    resize(1120, 760);
    setMinimumSize(850, 600);
    setStyleSheet("QDialog{background:#101522;color:#e7edff;} QLabel{color:#e7edff;} QListWidget{background:#131d2d;border:1px solid #293957;border-radius:8px;padding:6px;color:#dce8ff;} QListWidget::item{padding:10px;border-radius:5px;} QListWidget::item:selected{background:#29415f;color:#62d6ff;} QPlainTextEdit{background:#0b111d;color:#b9e8ff;border:1px solid #293957;border-radius:8px;padding:12px;font-family:Consolas,monospace;font-size:10pt;} QPushButton{background:#243650;color:#e7edff;border:1px solid #365276;border-radius:7px;padding:9px 15px;} QPushButton:hover{background:#315276;} ");
    auto *root = new QVBoxLayout(this);
    auto *top = new QHBoxLayout;
    m_creator = new QLabel(this);
    m_creator->setTextFormat(Qt::RichText);
    m_creator->setWordWrap(true);
    m_creator->setText("<b>👨‍💻 Mpanorina : Adelin Madec</b><br>📱 WhatsApp : <a href=\"https://wa.me/971551976892\" style=\"color:#62d6ff\">+971 55 197 6892</a><br>🚀 GENI_OS &nbsp; • &nbsp; 🎨 MDC Studio (.Mdc) &nbsp; • &nbsp; ZeroCable");
    m_creator->setOpenExternalLinks(true);
    m_creator->setStyleSheet("QLabel{background:#17243a;border:1px solid #2e4568;border-radius:9px;padding:12px;color:#dce8ff;}");
    m_language = new QPushButton("🇲🇬 Malagasy", this);
    connect(m_language, &QPushButton::clicked, this, [this] {
        m_malagasy = !m_malagasy;
        m_language->setText(m_malagasy ? "🇫🇷 Français" : "🇲🇬 Malagasy");
        rebuildLessons();
    });
    top->addWidget(m_creator, 1);
    top->addWidget(m_language);
    root->addLayout(top);
    auto *body = new QHBoxLayout;
    m_topics = new QListWidget(this);
    m_topics->setFixedWidth(255);
    auto *right = new QVBoxLayout;
    m_title = new QLabel(this);
    m_title->setWordWrap(true);
    m_title->setStyleSheet("font-size:20px;font-weight:700;color:#62d6ff;padding:8px 2px;");
    m_explanation = new QLabel(this);
    m_explanation->setWordWrap(true);
    m_explanation->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_explanation->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_explanation->setStyleSheet("font-size:14px;line-height:1.5;background:#17243a;border:1px solid #293957;border-radius:9px;padding:16px;");
    m_code = new QPlainTextEdit(this);
    m_code->setReadOnly(true);
    m_code->setMinimumHeight(210);
    m_copy = new QPushButton("Copier l'exemple", this);
    connect(m_copy, &QPushButton::clicked, this, [this] {
        QApplication::clipboard()->setText(m_code->toPlainText());
        m_copy->setText(m_malagasy ? "Voadika !" : "Copié !");
    });
    right->addWidget(m_title);
    right->addWidget(m_explanation, 1);
    auto *codeLabel = new QLabel(this);
    codeLabel->setText("EXEMPLE À COPIER");
    codeLabel->setStyleSheet("font-weight:700;color:#91a6c9;padding-top:6px;");
    right->addWidget(codeLabel);
    right->addWidget(m_code, 2);
    auto *bottom = new QHBoxLayout;
    bottom->addWidget(m_copy);
    bottom->addStretch();
    auto *close = new QPushButton("Fermer", this);
    connect(close, &QPushButton::clicked, this, &QDialog::accept);
    bottom->addWidget(close);
    right->addLayout(bottom);
    body->addWidget(m_topics);
    body->addLayout(right, 1);
    root->addLayout(body, 1);
    connect(m_topics, &QListWidget::currentRowChanged, this, &LearnDialog::showLesson);
    rebuildLessons();
}
void LearnDialog::rebuildLessons() {
    const int old = qMax(0, m_topics->currentRow());
    m_topics->clear();
    for (const auto &lesson : lessons)
        m_topics->addItem(QString::fromUtf8(m_malagasy ? lesson.mgTitle : lesson.frTitle));
    m_topics->setCurrentRow(qMin(old, m_topics->count() - 1));
    showLesson(m_topics->currentRow());
    m_copy->setText(m_malagasy ? "Adikao ny ohatra" : "Copier l'exemple");
}
void LearnDialog::showLesson(int index) {
    if (index < 0 || index >= int(sizeof(lessons) / sizeof(lessons[0]))) return;
    const Lesson &lesson = lessons[index];
    m_title->setText(QString::fromUtf8(m_malagasy ? lesson.mgTitle : lesson.frTitle));
    m_explanation->setText(QString::fromUtf8(m_malagasy ? lesson.mgText : lesson.frText));
    m_code->setPlainText(QString::fromUtf8(lesson.code));
    m_copy->setText(m_malagasy ? "Adikao ny ohatra" : "Copier l'exemple");
}
