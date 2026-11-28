#include "KnobWidget.h"

#include <QAccessible>
#include <QAccessibleWidget>
#include <QContextMenuEvent>
#include <QFocusEvent>
#include <QFontMetrics>
#include <QKeyEvent>
#include <QLineEdit>
#include <QLocale>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QWheelEvent>

#include <algorithm>
#include <cmath>

namespace {

constexpr double kStartAngle = 225.0;   // the minimum: down left
constexpr double kSweep = 270.0;        // clockwise to down right
constexpr int kDragPixels = 200;        // a drag over the whole range
constexpr double kPi = 3.14159265358979323846;
constexpr int kWheelNotch = 120;        // angleDelta() of one notch of a classic wheel

QColor (*g_accentSource)() = nullptr;

double ringWidthFor(int knobSize) {
    return std::max(2.5, knobSize / 13.0);
}

// The caption's font: a little smaller than the value's. A font given in pixels
// (a style sheet's "font-size: 12px") has no point size (-1), so it is scaled
// in pixels instead of falling to the smallest size.
QFont captionFont(const QFont &base) {
    QFont small = base;
    if (base.pointSizeF() > 0.0) {
        small.setPointSizeF(std::max(6.5, base.pointSizeF() * 0.86));
    } else if (base.pixelSize() > 0) {
        small.setPixelSize(std::max(9, int(std::lround(base.pixelSize() * 0.86))));
    }
    return small;
}

#if QT_CONFIG(accessibility)
// What assistive technology sees of a knob: a slider with its value, range
// and step that can also be set - what the spin boxes and sliders the knobs
// replaced offered. (Without it a knob is a nameless "client" area.)
class KnobAccessible : public QAccessibleWidget, public QAccessibleValueInterface {
public:
    explicit KnobAccessible(QWidget *knob) : QAccessibleWidget(knob, QAccessible::Slider) {}

    void *interface_cast(QAccessible::InterfaceType type) override {
        if (type == QAccessible::ValueInterface) return static_cast<QAccessibleValueInterface *>(this);
        return QAccessibleWidget::interface_cast(type);
    }
    QString text(QAccessible::Text t) const override {
        if (t == QAccessible::Value) return knob()->valueText();
        return QAccessibleWidget::text(t);
    }
    QVariant currentValue() const override { return knob()->value(); }
    void setCurrentValue(const QVariant &value) override {
        if (knob()->isEnabled()) knob()->setValue(value.toDouble());
    }
    QVariant maximumValue() const override { return knob()->maximum(); }
    QVariant minimumValue() const override { return knob()->minimum(); }
    QVariant minimumStepSize() const override { return knob()->singleStep(); }

private:
    KnobWidget *knob() const { return static_cast<KnobWidget *>(widget()); }
};

QAccessibleInterface *knobAccessible(const QString &className, QObject *object) {
    if (className == QLatin1String("KnobWidget") && object && object->isWidgetType()) {
        return new KnobAccessible(static_cast<QWidget *>(object));
    }
    return nullptr;
}
#endif

void installAccessibleFactory() {
#if QT_CONFIG(accessibility)
    static const bool installed = []() {
        QAccessible::installFactory(knobAccessible);
        return true;
    }();
    Q_UNUSED(installed);
#endif
}

} // namespace

void KnobWidget::setAccentSource(QColor (*source)()) {
    g_accentSource = source;
}

KnobWidget::KnobWidget(QWidget *parent) : QWidget(parent) {
    installAccessibleFactory(); // before anything asks for the knob's accessible interface
    setFocusPolicy(Qt::StrongFocus);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setCursor(Qt::SizeVerCursor);
    setToolTip(usageHint());
    updateAccessible();
}

QString KnobWidget::usageHint() {
    // Shift belongs to the drag: a wheel step is already the smallest step a knob has
    return tr("Drag up or down (Shift: finer), or use the wheel. Double-click: default. Enter: type a value.");
}

KnobWidget::KnobWidget(const QString &label, QWidget *parent) : KnobWidget(parent) {
    setLabel(label);
}

double KnobWidget::snapped(double value, double minimum, double maximum, double step) {
    if (maximum < minimum) std::swap(minimum, maximum);
    // NaN survives every step below (std::min/std::max hand it back): it would
    // become the knob's value and stay through every later step
    if (std::isnan(value)) return minimum;
    if (step > 0.0) value = minimum + std::round((value - minimum) / step) * step;
    return std::min(std::max(value, minimum), maximum);
}

double KnobWidget::dragged(double start, int pixels, bool fine, double minimum, double maximum) {
    const double perPixel = (maximum - minimum) / double(kDragPixels) * (fine ? 0.1 : 1.0);
    return std::min(std::max(start + pixels * perPixel, std::min(minimum, maximum)), std::max(minimum, maximum));
}

double KnobWidget::angleFor(double share) {
    return kStartAngle - std::min(std::max(share, 0.0), 1.0) * kSweep;
}

void KnobWidget::setRange(double minimum, double maximum) {
    _min = std::min(minimum, maximum);
    _max = std::max(minimum, maximum);
    _default = std::min(std::max(_default, _min), _max);
    setValue(_value);
    update();
}

void KnobWidget::setSingleStep(double step) {
    _step = step > 0.0 ? step : 1.0;
    setValue(_value);
}

void KnobWidget::setDecimals(int decimals) {
    _decimals = std::max(0, decimals);
    updateAccessible();
    updateGeometry();
    update();
}

void KnobWidget::setSuffix(const QString &suffix) {
    _suffix = suffix;
    updateAccessible();
    updateGeometry();
    update();
}

void KnobWidget::setSpecialValueText(const QString &text) {
    _special = text;
    updateAccessible();
    update();
}

void KnobWidget::setLabel(const QString &label) {
    _label = label;
    setAccessibleName(label);
    updateGeometry();
    update();
}

void KnobWidget::setDefaultValue(double value) {
    _default = snapped(value, _min, _max, _step);
    update();
}

void KnobWidget::setKnobSize(int diameter) {
    _knobSize = std::max(24, diameter);
    updateGeometry();
    update();
}

int KnobWidget::intValue() const {
    return int(std::lround(_value));
}

QString KnobWidget::valueText() const {
    if (!_special.isEmpty() && _value <= _min) return _special;
    return QLocale().toString(_value, 'f', _decimals) + _suffix;
}

void KnobWidget::setValue(double value) {
    // "nan" typed into the value field (or set from outside) is no number: the
    // value stays as it is
    if (std::isnan(value)) return;
    const double v = snapped(value, _min, _max, _step);
    if (v == _value) return;
    _value = v;
    // an open value field nobody typed into shows the new value: Enter there
    // must not write the old one back
    if (_edit && !_edit->isModified()) {
        _edit->setText(QLocale().toString(_value, 'f', _decimals));
        _edit->selectAll();
    }
    updateAccessible();
    update();
    emit valueChanged(_value);
}

void KnobWidget::updateAccessible() {
    // the value (or the way it is written) changed: a screen reader announces
    // it, UI Automation reads it from the knob's value interface
#if QT_CONFIG(accessibility)
    if (QAccessible::isActive()) {
        QAccessibleValueChangeEvent event(this, _value);
        QAccessible::updateAccessibility(&event);
    }
#endif
}

QSize KnobWidget::sizeHint() const {
    const QFontMetrics fm(font());
    const QFontMetrics fs(captionFont(font()));
    // the widest value: the ends of the range and the special text
    int textWidth = std::max(fm.horizontalAdvance(QLocale().toString(_max, 'f', _decimals) + _suffix),
                             fm.horizontalAdvance(QLocale().toString(_min, 'f', _decimals) + _suffix));
    textWidth = std::max(textWidth, fm.horizontalAdvance(_special));
    const int width = std::max({_knobSize + 16, textWidth + 8, fs.horizontalAdvance(_label) + 6});
    const int height = topMargin() + _knobSize + 4 + fm.height() + (_label.isEmpty() ? 0 : fs.height()) + 4;
    return QSize(width, height);
}

QSize KnobWidget::minimumSizeHint() const {
    return sizeHint();
}

int KnobWidget::topMargin() const {
    // The ring lies 1.5 px outside the knob, the default value's notch starts
    // half a ring width and 0.5 px beyond it and is 2.5 px long with a round
    // cap: a default near the middle of the range points straight up and must
    // not be cut off at the widget's top edge.
    return int(std::ceil(1.5 + ringWidthFor(_knobSize) / 2.0 + 0.5 + 2.5 + 0.6)) + 1;
}

QRectF KnobWidget::knobRect() const {
    return QRectF((width() - _knobSize) / 2.0, topMargin(), _knobSize, _knobSize);
}

QRect KnobWidget::editRect() const {
    // where the value is written; the field carries a style sheet without
    // border and padding, so the line fits (a theme's line edit padding
    // would cut the digits off in a field this short)
    const int top = int(knobRect().bottom()) + 3;
    return QRect(0, top, width(), QFontMetrics(font()).height() + 2);
}

void KnobWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QPalette pal = palette();
    const QPalette::ColorGroup group = isEnabled() ? QPalette::Active : QPalette::Disabled;
    const QColor themed = g_accentSource ? g_accentSource() : QColor();
    const QColor accent = !isEnabled() ? pal.color(group, QPalette::Mid)
                          : themed.isValid() ? themed : pal.color(group, QPalette::Highlight);
    const QColor text = pal.color(group, QPalette::WindowText);
    QColor track = pal.color(group, QPalette::WindowText);
    track.setAlphaF(isEnabled() ? 0.20 : 0.10);

    const QRectF knob = knobRect();
    const double share = _max > _min ? (_value - _min) / (_max - _min) : 0.0;
    const double ringWidth = ringWidthFor(_knobSize);
    const QRectF ring = knob.adjusted(-1.5, -1.5, 1.5, 1.5);

    // the ring: the range, and how much of it is turned up
    p.setPen(QPen(track, ringWidth, Qt::SolidLine, Qt::RoundCap));
    p.drawArc(ring, int(kStartAngle * 16), int(-kSweep * 16));
    if (share > 0.0) {
        p.setPen(QPen(accent, ringWidth, Qt::SolidLine, Qt::RoundCap));
        p.drawArc(ring, int(kStartAngle * 16), int(-share * kSweep * 16));
    }
    // the default value's place: a small notch outside the ring
    if (_max > _min) {
        const double a = angleFor((_default - _min) / (_max - _min)) * kPi / 180.0;
        const QPointF c = ring.center();
        const double r1 = ring.width() / 2.0 + ringWidth / 2.0 + 0.5, r2 = r1 + 2.5;
        QColor notch = text;
        notch.setAlphaF(isEnabled() ? 0.55 : 0.25);
        p.setPen(QPen(notch, 1.2, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(c.x() + r1 * std::cos(a), c.y() - r1 * std::sin(a)),
                   QPointF(c.x() + r2 * std::cos(a), c.y() - r2 * std::sin(a)));
    }

    // the knob: a cap that catches a little light from above
    const QRectF cap = knob.adjusted(ringWidth + 2.0, ringWidth + 2.0, -ringWidth - 2.0, -ringWidth - 2.0);
    const QColor base = pal.color(group, QPalette::Button);
    QLinearGradient light(cap.topLeft(), cap.bottomLeft());
    light.setColorAt(0.0, base.lighter(_hover || _dragging ? 165 : 140));
    light.setColorAt(1.0, base.darker(125));
    p.setPen(QPen(hasFocus() ? accent : base.darker(160), hasFocus() ? 1.6 : 1.0));
    p.setBrush(light);
    p.drawEllipse(cap);

    // the pointer
    const double angle = angleFor(share) * kPi / 180.0;
    const QPointF c = cap.center();
    const double r = cap.width() / 2.0;
    p.setPen(QPen(isEnabled() ? accent.lighter(125) : text, std::max(2.0, _knobSize / 18.0), Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(c.x() + 0.35 * r * std::cos(angle), c.y() - 0.35 * r * std::sin(angle)),
               QPointF(c.x() + 0.82 * r * std::cos(angle), c.y() - 0.82 * r * std::sin(angle)));

    // the value and the caption
    const QFontMetrics fm(font());
    const QRectF valueRect(0, knob.bottom() + 4.0, width(), fm.height());
    p.setPen(text);
    if (!_edit) p.drawText(valueRect, Qt::AlignHCenter | Qt::AlignVCenter, valueText());
    if (!_label.isEmpty()) {
        const QFont small = captionFont(font());
        p.setFont(small);
        QColor caption = text;
        caption.setAlphaF(isEnabled() ? 0.70 : 0.45);
        p.setPen(caption);
        p.drawText(QRectF(0, valueRect.bottom(), width(), QFontMetrics(small).height()), Qt::AlignHCenter | Qt::AlignVCenter,
                   _label);
    }
}

void KnobWidget::stepBy(double steps) {
    setValue(_value + steps * _step);
}

void KnobWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) {
        QWidget::mousePressEvent(event);
        return;
    }
    setFocus(Qt::MouseFocusReason);
    _dragging = true;
    _dragY = event->globalPosition().toPoint().y();
    _dragStart = _dragExact = _value;
    update();
    event->accept();
}

void KnobWidget::mouseMoveEvent(QMouseEvent *event) {
    if (!_dragging) {
        QWidget::mouseMoveEvent(event);
        return;
    }
    // from where the drag stood, so that pressing or letting go of Shift on the way
    // changes the gearing without a jump
    const int y = event->globalPosition().toPoint().y();
    _dragExact = dragged(_dragExact, _dragY - y, event->modifiers().testFlag(Qt::ShiftModifier), _min, _max);
    _dragY = y;
    setValue(_dragExact);
    event->accept();
}

void KnobWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && _dragging) {
        _dragging = false;
        update();
        event->accept();
        return;
    }
    QWidget::mouseReleaseEvent(event);
}

void KnobWidget::mouseDoubleClickEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        _dragging = false;
        setValue(_default);
        event->accept();
        return;
    }
    QWidget::mouseDoubleClickEvent(event);
}

void KnobWidget::wheelEvent(QWheelEvent *event) {
    // only a knob that has the focus turns with the wheel: a panel must scroll
    // past the others without changing them
    if (!hasFocus()) {
        event->ignore();
        return;
    }
    // A touchpad or a smooth wheel sends many events of a fraction of a notch:
    // they add up to full steps, the rest waits for the next event. A turn the
    // other way starts counting anew. macOS turns a wheel held with Shift into a
    // sideways one: a purely sideways turn counts like an upright one.
    const QPoint angle = event->angleDelta();
    const int delta = angle.y() != 0 ? angle.y() : angle.x();
    if ((delta > 0 && _wheelRemainder < 0) || (delta < 0 && _wheelRemainder > 0)) {
        _wheelRemainder = 0;
    }
    _wheelRemainder += delta;
    const int steps = _wheelRemainder / kWheelNotch;   // toward zero
    _wheelRemainder -= steps * kWheelNotch;
    if (steps != 0) stepBy(steps);
    event->accept();
}

bool KnobWidget::claimsKey(const QKeyEvent *event) const {
    // the keys of keyPressEvent(); a chord with Ctrl, Alt or Meta is left to the
    // window, as Qt's own editors leave it
    if (event->modifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier)) return false;
    switch (event->key()) {
    case Qt::Key_Up:
    case Qt::Key_Right:
    case Qt::Key_Plus:
    case Qt::Key_Down:
    case Qt::Key_Left:
    case Qt::Key_Minus:
    case Qt::Key_PageUp:
    case Qt::Key_PageDown:
    case Qt::Key_Home:
    case Qt::Key_End:
    case Qt::Key_Delete:
    case Qt::Key_Backspace:
    case Qt::Key_Return:
    case Qt::Key_Enter:
    case Qt::Key_F2:
        return true;
    case Qt::Key_Escape:
        return _edit != nullptr;   // only a typed value is dropped with it
    default:
        return false;
    }
}

bool KnobWidget::event(QEvent *event) {
    // A shortcut of the window on a key wins over the widget that has the focus,
    // unless that widget claims the key first. Without the claim an arrow, Delete
    // or F2 meant for the knob would run the window's action on that key and
    // never get here. The value field passes on what it does not claim itself,
    // so its Escape and Enter are covered as well.
    if (event->type() == QEvent::ShortcutOverride && claimsKey(static_cast<QKeyEvent *>(event))) {
        event->accept();
        return true;
    }
    if (event->type() == QEvent::FocusIn || event->type() == QEvent::FocusOut) {
        _wheelRemainder = 0; // a part notch belongs to the turn it came with
    }
    return QWidget::event(event);
}

bool KnobWidget::eventFilter(QObject *watched, QEvent *event) {
    // The value field is ended here, not by its editingFinished signal: that
    // one leaves Enter unhandled (the key would travel on to the knob and open
    // a new field at once) and never comes when the field is left untouched
    // (the field would stay on the knob, showing an old value).
    if (_edit && watched == _edit) {
        if (event->type() == QEvent::KeyPress) {
            const int key = static_cast<QKeyEvent *>(event)->key();
            if (key == Qt::Key_Return || key == Qt::Key_Enter || key == Qt::Key_Escape) {
                endEdit(key != Qt::Key_Escape);
                event->accept();
                return true;
            }
        } else if (event->type() == QEvent::FocusOut) {
            // The user went elsewhere: a typed number counts, an untouched
            // field just closes. Its own context menu or another application
            // in front keep it for when the user comes back.
            const Qt::FocusReason reason = static_cast<QFocusEvent *>(event)->reason();
            // A knob that is being disabled (a run starts) takes nothing: the
            // field loses the focus then, but the user did not confirm a number.
            if (reason != Qt::PopupFocusReason && reason != Qt::ActiveWindowFocusReason) {
                endEdit(isEnabled() && _edit->isModified());
            }
        }
    }
    return QWidget::eventFilter(watched, event);
}

void KnobWidget::keyPressEvent(QKeyEvent *event) {
    // While a value is typed the keys are the field's. One it leaves unhandled (an
    // arrow, a Page key) arrives here and must not turn the knob behind the field;
    // it is taken, so that a scrolling panel around the knob does not move either.
    // Escape goes on: it drops the typed value.
    if (_edit && event->key() != Qt::Key_Escape) {
        event->accept();
        return;
    }
    switch (event->key()) {
    case Qt::Key_Up:
    case Qt::Key_Right:
    case Qt::Key_Plus:
        stepBy(1);
        break;
    case Qt::Key_Down:
    case Qt::Key_Left:
    case Qt::Key_Minus:
        stepBy(-1);
        break;
    case Qt::Key_PageUp:
        stepBy(10);
        break;
    case Qt::Key_PageDown:
        stepBy(-10);
        break;
    case Qt::Key_Home:
        setValue(_min);
        break;
    case Qt::Key_End:
        setValue(_max);
        break;
    case Qt::Key_Delete:
    case Qt::Key_Backspace:
        setValue(_default);
        break;
    case Qt::Key_Return:
    case Qt::Key_Enter:
    case Qt::Key_F2:
        beginEdit();
        break;
    case Qt::Key_Escape:
        if (!_edit) {
            QWidget::keyPressEvent(event);
            return;
        }
        endEdit(false);   // the typed value is dropped
        break;
    default:
        QWidget::keyPressEvent(event);
        return;
    }
    event->accept();
}

void KnobWidget::contextMenuEvent(QContextMenuEvent *event) {
    beginEdit();
    event->accept();
}

void KnobWidget::beginEdit() {
    if (_edit || !isEnabled()) return;
    _edit = new QLineEdit(this);
    _edit->setObjectName(QStringLiteral("knobValueField"));
    // The themes give every line edit a border and a padding of 4 px: in a
    // field one text line high that cuts the digits off. This field has
    // neither (its own style sheet wins over the application's).
    _edit->setStyleSheet(QStringLiteral("QLineEdit#knobValueField { border: none; padding: 0px; margin: 0px; "
                                        "background: palette(base); color: palette(text); }"));
    _edit->installEventFilter(this);
    _edit->setAlignment(Qt::AlignHCenter);
    _edit->setFrame(false);
    _edit->setText(QLocale().toString(_value, 'f', _decimals));
    _edit->setGeometry(editRect());
    _edit->selectAll();
    _edit->show();
    _edit->setFocus(Qt::OtherFocusReason);
    update();
}

void KnobWidget::endEdit(bool accept) {
    if (!_edit) return;
    QLineEdit *edit = _edit;
    _edit = nullptr;
    // Closed by Enter or Escape the field has the focus and the knob takes it
    // back. Closed because the user clicked or tabbed elsewhere the focus has
    // already gone there - taking it back would send the next keys (a '-',
    // a Backspace) to the knob instead.
    const bool hadFocus = edit->hasFocus();
    if (accept) {
        // the number as typed: the locale's decimal sign or a point, a suffix ignored
        QString text = edit->text().trimmed();
        if (!_suffix.trimmed().isEmpty() && text.endsWith(_suffix.trimmed())) text.chop(_suffix.trimmed().size());
        bool ok = false;
        double v = QLocale().toDouble(text.trimmed(), &ok);
        if (!ok) v = text.trimmed().replace(QLatin1Char(','), QLatin1Char('.')).toDouble(&ok);
        if (ok) setValue(v);
    }
    if (hadFocus) setFocus(Qt::OtherFocusReason);
    edit->hide();
    edit->deleteLater();
    update();
}

void KnobWidget::enterEvent(QEnterEvent *event) {
    _hover = true;
    update();
    QWidget::enterEvent(event);
}

void KnobWidget::leaveEvent(QEvent *event) {
    _hover = false;
    update();
    QWidget::leaveEvent(event);
}

void KnobWidget::changeEvent(QEvent *event) {
    if (event->type() == QEvent::EnabledChange && !isEnabled()) {
        // A disabled knob gets no mouse release and takes no typed value: a drag
        // in progress ends here and an open value field closes without writing.
        _dragging = false;
        endEdit(false);
    }
    if (event->type() == QEvent::EnabledChange || event->type() == QEvent::PaletteChange
        || event->type() == QEvent::FontChange) {
        updateGeometry();
        update();
    }
    QWidget::changeEvent(event);
}

void KnobWidget::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    if (_edit) _edit->setGeometry(editRect());
}
