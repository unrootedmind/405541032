#ifndef ELECTROLAB_MAINWINDOW_HPP
#define ELECTROLAB_MAINWINDOW_HPP

#include <QMainWindow>
#include <QString>

#include "circuit.hpp"

class QAction;
class QLabel;
class QLineEdit;
class QPushButton;
class QRadioButton;
class QTableWidget;
class SchematicWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onNew();
    void onAnalyze();
    void onSave();
    void onLoad();
    void onAddResistor();
    void onUpdateResistor();
    void onRemoveResistor();
    void onVoltageEdited();
    void onTopologyChanged();
    void onSelectionChanged();

private:
    void buildActions();
    void buildUi();
    bool commitVoltage();
    bool readResistorInputs(QString& name, double& ohms);
    void showError(const QString& title, const QString& message);
    void refreshAll();
    void refreshResistorTable();
    void invalidateResults();
    QString suggestName() const;

    // Committed model: only ever modified through validated, all-or-nothing operations.
    electrolab::Circuit circuit_;

    QAction* newAct_ = nullptr;
    QAction* analyzeAct_ = nullptr;
    QAction* saveAct_ = nullptr;
    QAction* loadAct_ = nullptr;
    QAction* exitAct_ = nullptr;

    QLineEdit* voltageEdit_ = nullptr;
    QRadioButton* seriesRadio_ = nullptr;
    QRadioButton* parallelRadio_ = nullptr;
    QLineEdit* nameEdit_ = nullptr;
    QLineEdit* ohmsEdit_ = nullptr;
    QPushButton* addButton_ = nullptr;
    QPushButton* updateButton_ = nullptr;
    QPushButton* removeButton_ = nullptr;
    QLabel* countLabel_ = nullptr;
    QTableWidget* resistorTable_ = nullptr;

    QLabel* vsrcValue_ = nullptr;
    QLabel* reqValue_ = nullptr;
    QLabel* itotValue_ = nullptr;
    QLabel* ptotValue_ = nullptr;
    QLabel* lawLabel_ = nullptr;
    SchematicWidget* schematic_ = nullptr;
    QTableWidget* resultTable_ = nullptr;

    QString lastDir_;
};

#endif  // ELECTROLAB_MAINWINDOW_HPP
