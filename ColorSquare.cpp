#include "ColorSquare.h"

/**
 * @brief Constructs a ColorSquare widget with the specified color, parent widget, and dialog.
 * @param color The initial color of the square.
 * @param parent The parent widget of the ColorSquare (default is nullptr).
 * @param dialog The QDialog that contains this ColorSquare (default is nullptr).
 * @param is_active A boolean indicating whether the square is active (default is false).
 */
ColorSquare::ColorSquare(const QColor &color, QWidget *parent, 
        QDialog *dialog, bool is_active)
    : QFrame(parent),
      m_color(color),
      m_dialog(dialog),
      m_is_active(is_active)
{
    setFrameShape(QFrame::Box);
    setFixedSize(75, 75);
    setAutoFillBackground(true);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    QPalette p = palette(); 
    p.setColor(QPalette::Window, m_color);
    setPalette(p);
    // Install an event filter if the parent exists. I wanted  the events
    // to be handled by the parent dialog, but I also wanted to be able to
    // handle events in the ColorSquare class itself. So, I installed an event
    // filter on the parent dialog, which allows the ColorSquare to receive
    // events before the parent dialog does. This way, the ColorSquare can handle
    // events like mouse clicks and key presses, while still allowing the parent
    // dialog to handle events like closing the dialog or resizing the window.  
    if (m_dialog)
        installEventFilter(m_dialog);
}

/**
 * @brief Updates the square's stored color and visible background.
 *
 * Stores the provided QColor in m_color, updates the widget palette's
 * Window color, and reapplies the palette so the ColorSquare displays
 * the new color.
 *
 * @param color The new color to show in the square.
 */
void ColorSquare::setColor(const QColor &color)
{
    m_color = color;
    QPalette p = palette();
    p.setColor(QPalette::Window, m_color);
    setPalette(p);
}


/**
 * @brief Sets the opacity of the ColorSquare.
 * @param opacity A float value representing the opacity (0.0 to 1.0).
 */
void ColorSquare::setOpacity(float opacity)
{
    QPalette p = palette();
    QColor currentColor = p.color(QPalette::Window);
    currentColor.setAlphaF(opacity);
    p.setColor(QPalette::Window, currentColor);
    setPalette(p);
}

/**
 * @brief Retrieves the current color of the ColorSquare.
 * @return The current QColor of the square.
 */
QColor ColorSquare::color() const
{
    return m_color;
}

/**
 * @brief Checks if the ColorSquare is active.
 * @return true if the square is active, false otherwise.
 */
bool ColorSquare::isActive() const
{
    return m_is_active;
}


/**
 * @brief Sets the active state of the ColorSquare.
 * @param active A boolean indicating whether the square should be active.
 */
void ColorSquare::setActive(bool active)
{
    m_is_active = active;
}