#include "mainwindow.hpp"

#include <QAction>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QFrame>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QRadioButton>
#include <QSignalBlocker>
#include <QSplitter>
#include <QStatusBar>
#include <QStyle>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QToolBar>
#include <QVBoxLayout>
#include <filesystem>
#include <string>

#include "schematicwidget.hpp"

namespace {

const char* const kStyleSheet = R"QSS(
QMainWindow, QWidget { background: #11161d; color: #dbe4ee; font-size: 13px; }
QLabel, QRadioButton { background: transparent; }
QToolBar { background: #18202a; border: 0; border-bottom: 1px solid #2a3a4c; spacing: 8px; padding: 6px; }
QToolButton { background: #223042; border: 1px solid #2f435a; border-radius: 6px; padding: 7px 18px; color: #e8f1fa; font-weight: 600; }
QToolButton:hover { background: #2c4560; border-color: #4fc3f7; }
QToolButton:pressed { background: #1b2a3a; }
QMenuBar { background: #18202a; }
QMenuBar::item:selected, QMenu::item:selected { background: #2c4560; }
QMenu { background: #18202a; border: 1px solid #2a3a4c; }
QGroupBox { border: 1px solid #2a3a4c; border-radius: 8px; margin-top: 14px; padding: 14px 10px 10px 10px; }
QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; color: #7fc8ff; font-weight: 600; }
QLineEdit { background: #0c1015; border: 1px solid #2f435a; border-radius: 5px; padding: 6px 8px; selection-background-color: #2e78b7; }
QLineEdit:focus { border-color: #4fc3f7; }
QPushButton { background: #223042; border: 1px solid #2f435a; border-radius: 6px; padding: 6px 14px; }
QPushButton:hover { background: #2c4560; border-color: #4fc3f7; }
QPushButton:disabled { color: #5d6d7e; background: #161e28; border-color: #222f3d; }
QRadioButton::indicator { width: 14px; height: 14px; }
QTableWidget { background: #0e1319; alternate-background-color: #141b23; gridline-color: #223042; border: 1px solid #2a3a4c; border-radius: 6px; selection-background-color: #2e78b7; selection-color: #ffffff; }
QHeaderView::section { background: #1b2634; color: #9fd4ff; padding: 5px; border: 0; border-right: 1px solid #2a3a4c; font-weight: 600; }
QFrame#card { background: #18202a; border: 1px solid #2a3a4c; border-radius: 8px; }
QLabel#cardTitle { color: #8aa0b5; font-size: 11px; }
QLabel#cardValue { color: #ffd54f; font-size: 18px; font-weight: 700; }
QLabel#lawOk { color: #81c784; }
QLabel#lawBad { color: #ef5350; font-weight: 700; }
QLabel#hint { color: #8aa0b5; }
QStatusBar { background: #18202a; color: #8aa0b5; }
QSplitter::handle { background: #11161d; }
QScrollBar:vertical { background: #0e1319; width: 12px; }
QScrollBar::handle:vertical { background: #2f435a; border-radius: 5px; min-height: 24px; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
)QSS";

QString fmt(double v, int precision = 10) { return QString::number(v, 'g', precision); }

QTableWidgetItem* numberItem(const QString& text) {
    auto* item = new QTableWidgetItem(text);
    item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    return item;
}

QTableWidgetItem* textItem(const QString& text) {
    auto* item = new QTableWidgetItem(text);
    item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    return item;
}

QFrame* makeCard(const QString& title, QLabel*& valueLabel, QWidget* parent) {
    auto* card = new QFrame(parent);
    card->setObjectName(QStringLiteral("card"));
    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(12, 8, 12, 8);
    layout->setSpacing(2);
    auto* titleLabel = new QLabel(title, card);
    titleLabel->setObjectName(QStringLiteral("cardTitle"));
    valueLabel = new QLabel(QStringLiteral("\u2014"), card);
    valueLabel->setObjectName(QStringLiteral("cardValue"));
    valueLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(titleLabel);
    layout->addWidget(valueLabel);
    return card;
}

std::filesystem::path toPath(const QString& s) { return std::filesystem::path(s.toStdU16String()); }

const QString kOhm = QStringLiteral("\u03A9");

}  // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("ElectroLab \u2014 DC Resistive Circuit Analyzer"));
    resize(1180, 760);
    setStyleSheet(QString::fromUtf8(kStyleSheet));

    circuit_.setVoltage(12.0);

    buildActions();
    buildUi();
    refreshAll();
    statusBar()->showMessage(QStringLiteral("Ready"));
}

void MainWindow::buildActions() {
    newAct_ = new QAction(QStringLiteral("New"), this);
    newAct_->setShortcut(QKeySequence::New);
    connect(newAct_, &QAction::triggered, this, &MainWindow::onNew);

    analyzeAct_ = new QAction(QStringLiteral("Analyze"), this);
    analyzeAct_->setShortcut(QKeySequence(Qt::Key_F5));
    connect(analyzeAct_, &QAction::triggered, this, &MainWindow::onAnalyze);

    saveAct_ = new QAction(QStringLiteral("Save"), this);
    saveAct_->setShortcut(QKeySequence::Save);
    connect(saveAct_, &QAction::triggered, this, &MainWindow::onSave);

    loadAct_ = new QAction(QStringLiteral("Load"), this);
    loadAct_->setShortcut(QKeySequence::Open);
    connect(loadAct_, &QAction::triggered, this, &MainWindow::onLoad);

    exitAct_ = new QAction(QStringLiteral("Exit"), this);
    exitAct_->setShortcut(QKeySequence::Quit);
    connect(exitAct_, &QAction::triggered, this, &QWidget::close);

    QToolBar* bar = addToolBar(QStringLiteral("Main"));
    bar->setMovable(false);
    bar->setToolButtonStyle(Qt::ToolButtonTextOnly);
    bar->addAction(newAct_);
    bar->addAction(analyzeAct_);
    bar->addAction(saveAct_);
    bar->addAction(loadAct_);
    bar->addSeparator();
    bar->addAction(exitAct_);

    QMenu* fileMenu = menuBar()->addMenu(QStringLiteral("&File"));
    fileMenu->addAction(newAct_);
    fileMenu->addAction(loadAct_);
    fileMenu->addAction(saveAct_);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAct_);
    QMenu* analysisMenu = menuBar()->addMenu(QStringLiteral("&Analysis"));
    analysisMenu->addAction(analyzeAct_);
}

void MainWindow::buildUi() {
    auto* splitter = new QSplitter(Qt::Horizontal, this);
    splitter->setChildrenCollapsible(false);

    // ---------------- Left: circuit editor ----------------
    auto* left = new QWidget(splitter);
    auto* leftLayout = new QVBoxLayout(left);
    leftLayout->setContentsMargins(12, 12, 6, 12);
    leftLayout->setSpacing(10);

    auto* sourceBox = new QGroupBox(QStringLiteral("Source && Topology"), left);
    auto* sourceForm = new QFormLayout(sourceBox);
    voltageEdit_ = new QLineEdit(sourceBox);
    voltageEdit_->setPlaceholderText(QStringLiteral("0 \u2026 1e6"));
    voltageEdit_->setToolTip(QStringLiteral("DC source voltage in volts, range [0, 1e6]"));
    connect(voltageEdit_, &QLineEdit::editingFinished, this, &MainWindow::onVoltageEdited);
    sourceForm->addRow(QStringLiteral("Voltage (V)"), voltageEdit_);

    auto* topoRow = new QWidget(sourceBox);
    auto* topoLayout = new QHBoxLayout(topoRow);
    topoLayout->setContentsMargins(0, 0, 0, 0);
    seriesRadio_ = new QRadioButton(QStringLiteral("Series (S)"), topoRow);
    parallelRadio_ = new QRadioButton(QStringLiteral("Parallel (P)"), topoRow);
    seriesRadio_->setChecked(true);
    topoLayout->addWidget(seriesRadio_);
    topoLayout->addWidget(parallelRadio_);
    topoLayout->addStretch(1);
    connect(seriesRadio_, &QRadioButton::toggled, this, &MainWindow::onTopologyChanged);
    sourceForm->addRow(QStringLiteral("Connection"), topoRow);
    leftLayout->addWidget(sourceBox);

    auto* resBox = new QGroupBox(QStringLiteral("Resistors"), left);
    auto* resLayout = new QVBoxLayout(resBox);
    auto* editForm = new QFormLayout();
    nameEdit_ = new QLineEdit(resBox);
    nameEdit_->setPlaceholderText(QStringLiteral("unique name, no spaces"));
    ohmsEdit_ = new QLineEdit(resBox);
    ohmsEdit_->setPlaceholderText(QStringLiteral("0.001 \u2026 1e12"));
    editForm->addRow(QStringLiteral("Name"), nameEdit_);
    editForm->addRow(QStringLiteral("Value (\u03A9)"), ohmsEdit_);
    resLayout->addLayout(editForm);

    auto* buttonRow = new QHBoxLayout();
    addButton_ = new QPushButton(QStringLiteral("Add"), resBox);
    updateButton_ = new QPushButton(QStringLiteral("Update"), resBox);
    removeButton_ = new QPushButton(QStringLiteral("Remove"), resBox);
    buttonRow->addWidget(addButton_);
    buttonRow->addWidget(updateButton_);
    buttonRow->addWidget(removeButton_);
    resLayout->addLayout(buttonRow);
    connect(addButton_, &QPushButton::clicked, this, &MainWindow::onAddResistor);
    connect(updateButton_, &QPushButton::clicked, this, &MainWindow::onUpdateResistor);
    connect(removeButton_, &QPushButton::clicked, this, &MainWindow::onRemoveResistor);
    connect(nameEdit_, &QLineEdit::returnPressed, this, [this]() { ohmsEdit_->setFocus(); });
    connect(ohmsEdit_, &QLineEdit::returnPressed, this, &MainWindow::onAddResistor);

    resistorTable_ = new QTableWidget(0, 3, resBox);
    resistorTable_->setHorizontalHeaderLabels({QStringLiteral("#"), QStringLiteral("Name"), QStringLiteral("R (\u03A9)")});
    resistorTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    resistorTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    resistorTable_->setSelectionMode(QAbstractItemView::SingleSelection);
    resistorTable_->setAlternatingRowColors(true);
    resistorTable_->verticalHeader()->setVisible(false);
    resistorTable_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    resistorTable_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    resistorTable_->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    connect(resistorTable_, &QTableWidget::itemSelectionChanged, this, &MainWindow::onSelectionChanged);
    resLayout->addWidget(resistorTable_, 1);

    countLabel_ = new QLabel(resBox);
    countLabel_->setObjectName(QStringLiteral("hint"));
    resLayout->addWidget(countLabel_);
    leftLayout->addWidget(resBox, 1);

    // ---------------- Right: dashboard ----------------
    auto* right = new QWidget(splitter);
    auto* rightLayout = new QVBoxLayout(right);
    rightLayout->setContentsMargins(6, 12, 12, 12);
    rightLayout->setSpacing(10);

    auto* cards = new QHBoxLayout();
    cards->setSpacing(10);
    cards->addWidget(makeCard(QStringLiteral("SOURCE VOLTAGE"), vsrcValue_, right));
    cards->addWidget(makeCard(QStringLiteral("R_eq"), reqValue_, right));
    cards->addWidget(makeCard(QStringLiteral("I_total"), itotValue_, right));
    cards->addWidget(makeCard(QStringLiteral("P_total"), ptotValue_, right));
    rightLayout->addLayout(cards);

    lawLabel_ = new QLabel(right);
    lawLabel_->setObjectName(QStringLiteral("hint"));
    lawLabel_->setTextFormat(Qt::PlainText);
    lawLabel_->setWordWrap(true);
    rightLayout->addWidget(lawLabel_);

    schematic_ = new SchematicWidget(right);
    rightLayout->addWidget(schematic_);

    resultTable_ = new QTableWidget(0, 5, right);
    resultTable_->setHorizontalHeaderLabels({QStringLiteral("Name"), QStringLiteral("R (\u03A9)"), QStringLiteral("V (V)"),
                                             QStringLiteral("I (A)"), QStringLiteral("P (W)")});
    resultTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    resultTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    resultTable_->setAlternatingRowColors(true);
    resultTable_->verticalHeader()->setVisible(false);
    resultTable_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    rightLayout->addWidget(resultTable_, 1);

    splitter->addWidget(left);
    splitter->addWidget(right);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({380, 800});
    setCentralWidget(splitter);
}

void MainWindow::showError(const QString& title, const QString& message) {
    statusBar()->showMessage(title + QStringLiteral(": ") + message, 8000);
    QMessageBox::warning(this, title, message);
}

QString MainWindow::suggestName() const {
    for (std::size_t i = circuit_.size() + 1;; ++i) {
        const std::string candidate = "R" + std::to_string(i);
        if (!circuit_.hasName(candidate)) return QString::fromStdString(candidate);
    }
}

void MainWindow::invalidateResults() {
    const QString dash = QStringLiteral("\u2014");
    reqValue_->setText(dash);
    itotValue_->setText(dash);
    ptotValue_->setText(dash);
    resultTable_->setRowCount(0);
    lawLabel_->setObjectName(QStringLiteral("hint"));
    lawLabel_->style()->unpolish(lawLabel_);
    lawLabel_->style()->polish(lawLabel_);
    lawLabel_->setText(QStringLiteral("Press Analyze (F5) to compute the circuit."));
    vsrcValue_->setText(fmt(circuit_.voltage()) + QStringLiteral(" V"));
}

void MainWindow::refreshResistorTable() {
    const auto& list = circuit_.resistors();
    resistorTable_->setRowCount(static_cast<int>(list.size()));
    for (std::size_t i = 0; i < list.size(); ++i) {
        const int row = static_cast<int>(i);
        resistorTable_->setItem(row, 0, numberItem(QString::number(row + 1)));
        resistorTable_->setItem(row, 1, textItem(QString::fromStdString(list[i].name)));
        resistorTable_->setItem(row, 2, numberItem(fmt(list[i].ohms, 12)));
    }
    countLabel_->setText(QStringLiteral("%1 / %2 resistors").arg(static_cast<int>(list.size())).arg(static_cast<int>(electrolab::kMaxResistors)));
}

void MainWindow::refreshAll() {
    {
        const QSignalBlocker blockSeries(seriesRadio_);
        const QSignalBlocker blockParallel(parallelRadio_);
        const bool series = circuit_.topology() == electrolab::Topology::Series;
        seriesRadio_->setChecked(series);
        parallelRadio_->setChecked(!series);
    }
    voltageEdit_->setText(fmt(circuit_.voltage(), 17));
    refreshResistorTable();
    schematic_->setCircuit(circuit_);
    invalidateResults();
    nameEdit_->setText(suggestName());
    ohmsEdit_->clear();
    updateButton_->setEnabled(false);
    removeButton_->setEnabled(false);
}

bool MainWindow::commitVoltage() {
    double v = 0.0;
    const std::string text = voltageEdit_->text().toStdString();
    try {
        if (!electrolab::parseNumber(text, v))
            throw electrolab::CircuitError("Voltage '" + text + "' is not a valid number.");
        if (v == circuit_.voltage()) return true;
        circuit_.setVoltage(v);
    } catch (const electrolab::CircuitError& e) {
        voltageEdit_->setText(fmt(circuit_.voltage(), 17));  // revert first: avoids a repeated dialog on focus loss
        showError(QStringLiteral("Invalid voltage"), QString::fromUtf8(e.what()));
        return false;
    }
    voltageEdit_->setText(fmt(circuit_.voltage(), 17));
    schematic_->setCircuit(circuit_);
    invalidateResults();
    return true;
}

bool MainWindow::readResistorInputs(QString& name, double& ohms) {
    name = nameEdit_->text();
    const std::string text = ohmsEdit_->text().toStdString();
    if (!electrolab::parseNumber(text, ohms)) {
        showError(QStringLiteral("Invalid resistance"),
                  QStringLiteral("'%1' is not a valid number.").arg(ohmsEdit_->text()));
        return false;
    }
    return true;
}

// ---------------------------------------------------------------- slots

void MainWindow::onVoltageEdited() { commitVoltage(); }

void MainWindow::onTopologyChanged() {
    circuit_.setTopology(seriesRadio_->isChecked() ? electrolab::Topology::Series : electrolab::Topology::Parallel);
    schematic_->setCircuit(circuit_);
    invalidateResults();
}

void MainWindow::onSelectionChanged() {
    const int row = resistorTable_->currentRow();
    const bool valid = row >= 0 && resistorTable_->selectionModel()->hasSelection() &&
                       static_cast<std::size_t>(row) < circuit_.size();
    updateButton_->setEnabled(valid);
    removeButton_->setEnabled(valid);
    if (valid) {
        const electrolab::Resistor& r = circuit_.resistors()[static_cast<std::size_t>(row)];
        nameEdit_->setText(QString::fromStdString(r.name));
        ohmsEdit_->setText(fmt(r.ohms, 17));
    }
}

void MainWindow::onAddResistor() {
    QString name;
    double ohms = 0.0;
    if (!readResistorInputs(name, ohms)) return;
    try {
        circuit_.addResistor(name.toStdString(), ohms);
    } catch (const electrolab::CircuitError& e) {
        showError(QStringLiteral("Cannot add resistor"), QString::fromUtf8(e.what()));
        return;
    }
    resistorTable_->clearSelection();
    refreshResistorTable();
    schematic_->setCircuit(circuit_);
    invalidateResults();
    nameEdit_->setText(suggestName());
    ohmsEdit_->clear();
    nameEdit_->setFocus();
    nameEdit_->selectAll();
    statusBar()->showMessage(QStringLiteral("Resistor added."), 3000);
}

void MainWindow::onUpdateResistor() {
    const int row = resistorTable_->currentRow();
    if (row < 0) return;
    QString name;
    double ohms = 0.0;
    if (!readResistorInputs(name, ohms)) return;
    try {
        circuit_.updateResistor(static_cast<std::size_t>(row), name.toStdString(), ohms);
    } catch (const electrolab::CircuitError& e) {
        showError(QStringLiteral("Cannot update resistor"), QString::fromUtf8(e.what()));
        return;
    }
    refreshResistorTable();
    resistorTable_->selectRow(row);
    schematic_->setCircuit(circuit_);
    invalidateResults();
    statusBar()->showMessage(QStringLiteral("Resistor updated."), 3000);
}

void MainWindow::onRemoveResistor() {
    const int row = resistorTable_->currentRow();
    if (row < 0) return;
    try {
        circuit_.removeResistor(static_cast<std::size_t>(row));
    } catch (const electrolab::CircuitError& e) {
        showError(QStringLiteral("Cannot remove resistor"), QString::fromUtf8(e.what()));
        return;
    }
    resistorTable_->clearSelection();
    refreshResistorTable();
    schematic_->setCircuit(circuit_);
    invalidateResults();
    nameEdit_->setText(suggestName());
    ohmsEdit_->clear();
    updateButton_->setEnabled(false);
    removeButton_->setEnabled(false);
    statusBar()->showMessage(QStringLiteral("Resistor removed."), 3000);
}

void MainWindow::onNew() {
    if (circuit_.size() > 0) {
        const auto answer = QMessageBox::question(this, QStringLiteral("New circuit"),
                                                  QStringLiteral("Discard the current circuit and start a new one?"));
        if (answer != QMessageBox::Yes) return;
    }
    circuit_ = electrolab::Circuit();
    circuit_.setVoltage(12.0);
    refreshAll();
    statusBar()->showMessage(QStringLiteral("New circuit created."), 3000);
}

void MainWindow::onAnalyze() {
    if (!commitVoltage()) return;
    electrolab::AnalysisResult res;
    try {
        res = circuit_.analyze();
    } catch (const electrolab::CircuitError& e) {
        showError(QStringLiteral("Cannot analyze"), QString::fromUtf8(e.what()));
        return;
    }

    vsrcValue_->setText(fmt(res.sourceVoltage) + QStringLiteral(" V"));
    reqValue_->setText(fmt(res.equivalentResistance) + QStringLiteral(" ") + kOhm);
    itotValue_->setText(fmt(res.totalCurrent) + QStringLiteral(" A"));
    ptotValue_->setText(fmt(res.totalPower) + QStringLiteral(" W"));

    resultTable_->setRowCount(static_cast<int>(res.items.size()));
    for (std::size_t i = 0; i < res.items.size(); ++i) {
        const int row = static_cast<int>(i);
        const electrolab::ResistorResult& it = res.items[i];
        resultTable_->setItem(row, 0, textItem(QString::fromStdString(it.name)));
        resultTable_->setItem(row, 1, numberItem(fmt(it.resistance)));
        resultTable_->setItem(row, 2, numberItem(fmt(it.voltage)));
        resultTable_->setItem(row, 3, numberIte
