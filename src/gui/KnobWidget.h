#ifndef KNOBWIDGET_H
#define KNOBWIDGET_H

/*
 * A rotary knob as audio software has them: a number you turn.
 *
 *   drag up / down     turns it (Shift: ten times finer)
 *   wheel, arrow keys  one step (Page keys: ten; Home / End: the ends)
 *   double-click       back to the default value (its place is marked on the ring)
 *   Enter, F2 or a right-click   type the value
 *
 * A wheel step is a full notch: the smaller steps of a touchpad or a smooth
 * wheel add up until they make one. The value field takes the number with
 * Enter and drops it with Escape; leaving it (a click or Tab elsewhere) takes
 * a number that was typed and drops an untouched field, and the focus stays
 * where the user put it.
 *
 * Screen readers and UI Automation see a slider with its caption, value and
 * range, and can set the value.
 *
 * These keys are the knob's while it (or its value field) has the focus: a
 * shortcut of the window on the same key does not run then. A chord with Ctrl,
 * Alt or Meta stays the window's.
 *
 * The ring shows where the value sits in its range, the value itself is written
 * under the knob and the caption under that. Values lie on a grid of single
 * steps from the minimum, so what is shown is what is stored. Colours come from
 * the palette (the highlight colour for the value), so it follows the themes.
 *
 * The interface mirrors QDoubleSpinBox where they overlap (range, single step,
 * decimals, suffix, special value text, value, valueChanged), so a knob can
 * take a spin box's place.
 */

#include <QColor>
#include <QString>
#include <QWidget>

class QLineEdit;

class KnobWidget : public QWidget {
    Q_OBJECT
    Q_PROPERTY(double value READ value WRITE setValue NOTIFY valueChanged USER true)

public:
    explicit KnobWidget(QWidget *parent = nullptr);
    KnobWidget(const QString &label, QWidget *parent);

    void setRange(double minimum, double maximum);
    double minimum() const { return _min; }
    double maximum() const { return _max; }
    void setSingleStep(double step);
    double singleStep() const { return _step; }
    void setDecimals(int decimals);
    int decimals() const { return _decimals; }
    void setSuffix(const QString &suffix);
    /** Shown instead of the number at the minimum ("auto", "off", "random"). */
    void setSpecialValueText(const QString &text);
    /** The caption under the value. */
    void setLabel(const QString &label);
    QString label() const { return _label; }
    /** Where a double-click goes back to; marked on the ring. */
    void setDefaultValue(double value);
    double defaultValue() const { return _default; }
    /** The diameter of the knob itself in pixels (default 40). */
    void setKnobSize(int diameter);

    double value() const { return _value; }
    int intValue() const;
    /** The value as it is written under the knob. */
    QString valueText() const;
    /** How a knob is turned, in a sentence - the default tool tip; a caller
     *  with a tool tip of its own may add it. */
    static QString usageHint();
    /** Where every knob gets its accent colour from (the ring's value, the
     *  pointer). A style sheet's accent is not in the palette, so the
     *  application hands its theme's in; without a source it is the palette's
     *  highlight colour. Asked at every repaint: a theme change shows at once. */
    static void setAccentSource(QColor (*source)());

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

    // ---- pure helpers (unit-tested) ------------------------------------------
    /** \a value onto the grid of \a step from \a minimum, within the range. */
    static double snapped(double value, double minimum, double maximum, double step);
    /** The value a drag of \a pixels (up = positive) leads to from \a start:
     *  200 pixels are the whole range, a tenth of that when \a fine. */
    static double dragged(double start, int pixels, bool fine, double minimum, double maximum);
    /** The pointer's angle in degrees for a share of the range (0..1): 225 at
     *  the minimum (down left), clockwise through the top to -45 (down right). */
    static double angleFor(double share);

public slots:
    void setValue(double value);

signals:
    void valueChanged(double value);

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void changeEvent(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void stepBy(double steps);
    void beginEdit();
    /** Closes the value field: \a accept takes its number. The knob takes the
     *  focus back only when the field had it (Enter, Escape) - not when the
     *  field closes because the user went elsewhere. */
    void endEdit(bool accept);
    void updateAccessible();
    bool claimsKey(const QKeyEvent *event) const;
    QRectF knobRect() const;
    /** Room above the knob for the ring and the default value's notch. */
    int topMargin() const;
    /** Where the value field sits and how tall it is. */
    QRect editRect() const;

    double _min = 0.0;
    double _max = 100.0;
    double _step = 1.0;
    double _value = 0.0;
    double _default = 0.0;
    int _decimals = 0;
    int _knobSize = 40;
    QString _suffix;
    QString _special;
    QString _label;
    bool _dragging = false;
    bool _hover = false;
    int _dragY = 0;
    double _dragStart = 0.0;
    double _dragExact = 0.0;
    /** Wheel movement short of a full notch (120 units), kept for the next
     *  event: a touchpad sends many small ones. */
    int _wheelRemainder = 0;
    QLineEdit *_edit = nullptr;
};

#endif // KNOBWIDGET_H
