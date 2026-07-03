#include "Utility.h"

#include <QLayout>
#include <QLayoutItem>
#include <QWidget>

/**
 * Clears all child widgets from the specified QWidget.
 * @param widget The QWidget to clear.
 */
void Utility::clearWidget(QWidget *widget)
{
    if (!widget)
        return;

    if (QLayout *layout = widget->layout())
    {
        QLayoutItem *item = nullptr;

        while ((item = layout->takeAt(0)) != nullptr)
        {
            // Delete child widget
            if (QWidget *childWidget = item->widget())
            {
                childWidget->deleteLater();
            }

            // Recursively delete nested layout
            if (QLayout *childLayout = item->layout())
            {
                delete childLayout;
            }

            delete item;
        }
    }
}