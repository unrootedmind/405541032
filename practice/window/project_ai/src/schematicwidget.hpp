#ifndef ELECTROLAB_SCHEMATICWIDGET_HPP
#define ELECTROLAB_SCHEMATICWIDGET_HPP

#include <QString>
#include <QStringList>
#include <QWidget>

#include "circuit.hpp"

/// Simple schematic of the circuit: battery plus resistors drawn in series or in parallel.
class SchematicWidget : public QWidget {
    Q_OBJECT

public:
    explicit SchematicWidget(QWidget* parent = nullptr);

    void setCircuit(const electrolab::Circuit& circuit);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    electrolab::Topology topology_ = electrolab::Topology::Series;
    QString voltageText_;
    QStringList names_;
    QStringList values_;
};

#endif  // ELECTROLAB_SCHEMATICWIDGET_HPP
