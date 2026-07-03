#include <QApplication>
#include "Mastermind.h"

/**
 * @brief The main function initializes the QApplication and displays the Mastermind dialog.
 * @param argc The number of command-line arguments.
 * @param argv The array of command-line argument strings.
 * @return The exit status of the application.
 */
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Mastermind dialog;
    dialog.show();

    return app.exec();
}