#ifndef COLORSQUARE_H
#define COLORSQUARE_H

#include <QFrame>
#include <QColor>
#include <QPalette>
#include <QDialog>
#include <QWidget>
#include <iostream>

/**
 * @brief The ColorSquare class represents a square widget that displays a color.
 * It inherits from QFrame and provides functionality to set and retrieve the color,
 * as well as manage its active state and opacity.
 */
class ColorSquare : public QFrame
{
    /**
     * @brief The Q_OBJECT macro is necessary for all classes that define signals and slots in Qt.
     */
    Q_OBJECT

public:
    /**
     * @brief Constructs a ColorSquare widget with the specified color, parent widget, and dialog.
     * @param color The initial color of the square.
     * @param parent The parent widget of the ColorSquare (default is nullptr).
     * @param dialog The QDialog that contains this ColorSquare (default is nullptr).
     * @param is_active A boolean indicating whether the square is active (default is false).
     */
    explicit ColorSquare(const QColor &color,
                         QWidget *parent = nullptr,
                         QDialog *dialog = nullptr,
                         bool is_active = false);


    /**
     * @brief Sets the color of the ColorSquare.
     * @param color The new color to set.
     */                     
    void setColor(const QColor &color);

    /**
     * @brief Retrieves the current color of the ColorSquare.
     * @return The current QColor of the square.
     */
    QColor color() const;

    /**
     * @brief Checks if the ColorSquare is active.
     * @return true if the square is active, false otherwise.
     */
    bool isActive() const;

    /**
     * @brief Sets the active state of the ColorSquare.
     * @param active A boolean indicating whether the square should be active.
     */
    void setActive(bool active);

    /**
     * @brief Sets the opacity of the ColorSquare.
     * @param opacity A float value representing the opacity (0.0 to 1.0).
     */
    void setOpacity(float opacity);
private:
    // The current color of the ColorSquare.
    QColor m_color;
    // A pointer to the QDialog that contains this ColorSquare.
    QDialog *m_dialog;
    // A boolean indicating whether the ColorSquare is active.
    bool m_is_active = false;

};

#endif // COLORSQUARE_H