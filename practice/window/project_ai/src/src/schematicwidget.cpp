#include "schematicwidget.hpp"

#include <QPaintEvent>
#include <QPainter>
#include <QPen>
#include <QRectF>
#include <algorithm>

namespace {

const QColor kBackground(0x0e, 0x13, 0x19);
const QColor kWire(0x4f, 0xc3, 0xf7);
const QColor kBoxFill(0x1b, 0x26, 0x34);
const QColor kBoxEdge(0xff, 0xb3, 0x00);
const QColor kText(0xdb, 0xe4, 0xee);
const QColor kMuted(0x8a, 0xa0, 0xb5);

void drawBattery(QPainter& p, double x, double yTop, double yBottom, const QString& label) {
    const double ym = (yTop + yBottom) / 2.0;
    p.setPen(QPen(kWire, 2));
    p.drawLine(QPointF(x, yTop), QPointF(x, ym - 6));
    p.drawLine(QPointF(x, ym + 6), QPointF(x, yBottom));
    p.setPen(QPen(kBoxEdge, 3));
    p.drawLine(QPointF(x - 16, ym - 6), QPointF(x + 16, ym - 6));  // long plate (+)
    p.setPen(QPen(kBoxEdge, 3));
    p.drawLine(QPointF(x - 9, ym + 6), QPointF(x + 9, ym + 6));  // short plate (-)
    p.setPen(kMuted);
    p.drawText(QRectF(x + 20, ym - 22, 20, 16), Qt::AlignLeft | Qt::AlignVCenter, QStringLiteral("+"));
    p.setPen(kText);
    p.drawText(QRectF(x - 74, ym - 10, 54, 20), Qt::AlignRight | Qt::AlignVCenter, label);
}

void drawBox(QPainter& p, const QRectF& r) {
    p.setPen(QPen(kBoxEdge, 2));
    p.setBrush(kBoxFill);
    p.drawRoundedRect(r, 3, 3);
    p.setBrush(Qt::NoBrush);
}

QString elided(const QPainter& p, const QString& s, int width) {
    return p.fontMetrics().elidedText(s, Qt::ElideRight, width);
}

}  // namespace

SchematicWidget::SchematicWidget(QWidget* parent) : QWidget(parent) {
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
}

QSize SchematicWidget::sizeHint() const { return QSize(520, 240); }
QSize SchematicWidget::minimumSizeHint() const { return QSize(320, 200); }

void SchematicWidget::setCircuit(const electrolab::Circuit& circuit) {
    topology_ = circuit.topology();
    voltageText_ = QString::number(circuit.voltage(), 'g', 8) + QStringLiteral(" V");
    names_.clear();
    values_.clear();
    for (const electrolab::Resistor& r : circuit.resistors()) {
        names_.push_back(QString::fromStdString(r.name));
        values_.push_back(QString::number(r.ohms, 'g', 6) + QStringLiteral(" \u03A9"));
    }
    update();
}

void SchematicWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.fillRect(rect(), kBackground);

    const QRectF area = QRectF(rect()).adjusted(84, 40, -34, -40);
    if (area.width() < 140 || area.height() < 80) return;

    const double xl = area.left();
    const double xr = area.right();
    const double yt = area.top();
    const double yb = area.bottom();
    const double ym = (yt + yb) / 2.0;

    const int n = static_cast<int>(names_.size());
    if (n == 0) {
        p.setPen(kMuted);
        p.drawText(rect(), Qt::AlignCenter, QStringLiteral("Add resistors to see the schematic"));
        return;
    }

    const bool series = topology_ == electrolab::Topology::Series;
    const int slotWidth = series ? 100 : 120;
    const int slots = std::clamp(static_cast<int>((xr - xl) / slotWidth), 1, 6);
    const int shown = std::min(n, slots);

    // Wires.
    p.setPen(QPen(kWire, 2));
    p.drawLine(QPointF(xl, yt), QPointF(xr, yt));
    p.drawLine(QPointF(xl, yb), QPointF(xr, yb));
    p.drawLine(QPointF(xr, yt), QPointF(xr, yb));
    drawBattery(p, xl, yt, yb, voltageText_);

    if (series) {
        for (int i = 0; i < shown; ++i) {
            const double cx = xl + (i + 1) * (xr - xl) / (shown + 1);
            drawBox(p, QRectF(cx - 28, yt - 11, 56, 22));
            p.setPen(kText);
            p.drawText(QRectF(cx - 48, yt - 38, 96, 16), Qt::AlignHCenter | Qt::AlignVCenter,
                       elided(p, names_[i], 92));
            p.setPen(kMuted);
            p.drawText(QRectF(cx - 48, yt + 14, 96, 16), Qt::AlignHCenter | Qt::AlignVCenter,
                       elided(p, values_[i], 92));
        }
    } else {
        for (int i = 0; i < shown; ++i) {
            const double cx = xl + (i + 1) * (xr - xl) / (shown + 1);
            p.setPen(QPen(kWire, 2));
            p.drawLine(QPointF(cx, yt), QPointF(cx, yb));
            drawBox(p, QRectF(cx - 11, ym - 28, 22, 56));
            p.setPen(kText);
            p.drawText(QRectF(cx + 16, ym - 20, 84, 18), Qt::AlignLeft | Qt::AlignVCenter,
                       elided(p, names_[i], 80));
            p.setPen(kMuted);
            p.drawText(QRectF(cx + 16, ym + 2, 84, 18), Qt::AlignLeft | Qt::AlignVCenter,
                       elided(p, values_[i], 80));
        }
    }

    if (n > shown) {
        p.setPen(kMuted);
        p.drawText(QRectF(xl, yb + 8, xr - xl, 18), Qt::AlignCenter,
                   QStringLiteral("+ %1 more resistor(s) not drawn").arg(n - shown));
    }
}
