#ifndef MASTERMIND_H
#define MASTERMIND_H

#include <QDialog>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QColor>

#include <array>
#include <vector>
#include <string>

#include "ColorSquare.h"

/**
 * @brief The Mastermind class represents the main game dialog for the Mastermind game.
 * It provides the user interface and game logic for playing the game.
 */
class Mastermind : public QDialog
{   
    // The Q_OBJECT macro is necessary for all classes that define signals and slots in Qt.
    Q_OBJECT

public:
    /**
     * @brief Constructs a Mastermind dialog with an optional parent widget.
     * @param parent The parent widget of the dialog (default is nullptr).
     */
    explicit Mastermind(QWidget *parent = nullptr);

protected:

    /**
     * @brief Overrides the eventFilter method to handle custom event filtering.
     * @param obj The object that received the event.
     * @param event The event to be filtered.
     * @return true if the event is handled, false otherwise.
     */
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    /**
     * @brief Slot that is called when the guess button is clicked.
     * It processes the current guesses and updates the game state.
     */
    void guessButtonClicked();

    /**
     * @brief Slot that is called when the reset button is clicked.
     * It resets the game state and user interface to start a new game.
     */
    void resetButtonClicked();

    /**
     * @brief Slot that is called when the about button is clicked.
     * It displays information about the game and its rules.
     */
    void aboutButtonClicked();

private:

    /**
     * @brief Enum representing the direction of arrow key presses for color selection.
     */
    enum class ArrowDirection
    {
        Up,
        Down
    };


    static constexpr int COLUMNS = 4; // Number of columns in the game grid

    static constexpr int MAX_ROWS = 10; // Maximum number of rows for guesses

    static constexpr int MAX_COLORS = 6; // Maximum number of colors available for the game

    /**
     * @brief Displays a dialog with instructio/    ns for playing the game.
     */
    void showInstructionsDialog();

    /**
     * @brief Loads the instructions for the game from a text file.
     * @return A QString containing the instructions text.
     */
    QString loadInstructions() const;

    /**
     * @brief A vector of arrays, each containing pointers to ColorSquare widgets.
     */
    std::vector<std::array<ColorSquare*, COLUMNS>> squares;

    /**
     * @brief An array of pointers to ColorSquare widgets representing the current guesses.
     */
    std::array<ColorSquare*, COLUMNS> currentGuesses;

    /**
     * @brief A pair representing the position of the currently hovered square in the grid.
     */
    std::pair<int,int> hoveredPosition = {0,0};

    /**
     * @brief An array of QColor objects representing the available colors for the game.
     *        This is how we map an integer index to a specific color in the game.
     */
    std::array<QColor, MAX_COLORS> colors
    {
        Qt::red,
        Qt::green,
        Qt::blue,
        Qt::yellow,
        Qt::magenta,
        Qt::cyan,
    };

    /**
     * @brief An array of QColor objects representing the secret code colors.
     */
    std::array<QColor, COLUMNS> keyColors;

    /**
     * @brief Pointers to the guess button in the user interface.
     */
    QPushButton *guessButton = nullptr;

    /**
     * @brief Pointers to the reset button in the user interface.
     */
    QPushButton *resetButton = nullptr;

    QPushButton *aboutButton = nullptr; 

    /**
     * @brief Pointer to the label that displays the header message in the user interface.
     */
    QLabel *headerMsg = nullptr;

    /**
     * @brief Pointer to the container widget that holds the grid layout of color squares.
     */
    QWidget *gridAreaContainerWidget = nullptr;

    /**
     * @brief Pointer to the grid layout that arranges the color squares in the user interface.
     */
    QGridLayout *gridLayout = nullptr;

    /**
     * @brief Pointer to the horizontal box layout that holds the secret code squares.
     */
    QHBoxLayout *secretCodeLayout = nullptr;

    /**
     * @brief The row number of the current guess.
     */
    int row = 0;

    /**
     * @brief A string representing the message displayed to the user when they need to guess the code.
     */
    std::string codeStr = "Try to guess the code.";

    /**
     * @brief Resets the user interface and game state to start a new game.
     */
    void resetUI();

    /**
     * @brief Deactivates the last row of color squares in the grid layout.
     *        This is used to prevent further interaction with the previous guess.
     */
    void deactivateLastRow();

    /**
     * @brief Adds a new row of color squares to the grid layout for the user to make a guess.
     * @param row The row index where the new row will be added.
     */
    void addRow(int row);

    /**
     * @brief Initializes the current guesses with white ColorSquare widgets.
     * @param layout The layout where the current guess squares will be added.
     */
    void initializeCurrrentGuesses(QHBoxLayout *layout);

    /**
     * @brief Updates the color of a ColorSquare based on the specified arrow direction.
     * @param square The ColorSquare to be updated.
     * @param direction The direction of the arrow key press (Up or Down).
     */
    void updateSquare(ColorSquare *square,
                      ArrowDirection direction = ArrowDirection::Up);

    /**
     * @brief Generates a random secret code consisting of colors.
     * @return An array of QColor objects representing the random secret code.
     */
    std::array<QColor, COLUMNS> getRandomCodes();

    /**
     * @brief Updates the current guesses based on the user's input.
     *        This method is called when the user makes a guess.
     */
    void updateCurrentGuesses();

    /**
     * @brief Checks if the user's current guesses match the secret code.
     * @return true if the secret code is correctly guessed, false otherwise.
     */
    bool isSecretCodeCorrect();
};

#endif