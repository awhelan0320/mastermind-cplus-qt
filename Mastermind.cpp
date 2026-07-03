#include "Mastermind.h"

#include <QApplication>
#include <QFrame>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPalette>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QFile>
#include <QTextStream>
#include <QTextEdit>
#include <QDialogButtonBox>


#include "Utility.h"

/**
 * @brief Constructs a Mastermind dialog with an optional parent widget.
 * @param parent The parent widget of the dialog (default is nullptr).
 */
Mastermind::Mastermind(QWidget *parent)
    : QDialog(parent)
{

        setWindowTitle("Mastermind");
        resize(600, 600);
        setFocusPolicy(Qt::StrongFocus);

        setMouseTracking(true);


        keyColors = getRandomCodes();
        auto *mainLayout = new QVBoxLayout(this);
        mainLayout->setContentsMargins(0, 0, 0, 0);
        mainLayout->setSpacing(0);

        // ----- Start Header Layout-----
        auto *headerLayout = new QVBoxLayout;
        headerLayout->setContentsMargins(0, 0, 0, 0);
        headerLayout->setSpacing(0);
        headerMsg = new QLabel(codeStr.c_str());
        headerMsg->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
        headerMsg->setStyleSheet(
            "font-size:11pt;"
            "font-weight:italic;"
            "margin:5px;"
            "padding:5px;"
        );
   
        headerMsg->setContentsMargins(0,0,0,0);
        headerMsg->setMargin(0);
        headerLayout->addWidget(headerMsg);

        // ----- Header -----
        secretCodeLayout = new QHBoxLayout;
        secretCodeLayout->setContentsMargins(0, 20, 0, 20);
        headerLayout->addLayout(secretCodeLayout);
        initializeCurrrentGuesses(secretCodeLayout);
        mainLayout->addLayout(headerLayout, 0);

        // ----- Emd Header Layout-----
        // ----- Start Gridlayout/Scrollable area in the middle-----
        gridAreaContainerWidget = new QWidget();
        gridAreaContainerWidget->setSizePolicy(
            QSizePolicy::Preferred,
            QSizePolicy::Maximum);

        gridLayout = new QGridLayout(gridAreaContainerWidget);

        gridLayout->setAlignment(Qt::AlignTop  | Qt::AlignHCenter);
        gridLayout->setContentsMargins(0,20,0,20);
        gridLayout->setHorizontalSpacing(60);
        gridLayout->setVerticalSpacing(10);

        QScrollArea *scrollArea = new QScrollArea(this);
        scrollArea->setWidget(gridAreaContainerWidget); // Put the container widget into the scroll area
        scrollArea->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
        scrollArea->setWidgetResizable(true);     
       
        gridAreaContainerWidget->adjustSize();
        mainLayout->addWidget(scrollArea, 1); 
        // ----- End Gridlayout/Scrollable area in the middle-----
        //------ Footer
        guessButton = new QPushButton("Guess", this);
        guessButton->setFixedSize(100, 40);   // Small guessButton
        resetButton = new QPushButton("Reset", this);
        resetButton->setFixedSize(100, 40);   // Small resetButton
        aboutButton = new QPushButton("About", this);
        aboutButton->setFixedSize(100, 40);   // Small aboutButton

        auto *footerLayout = new QHBoxLayout;
        footerLayout->setContentsMargins(0, 20, 0, 20);
        footerLayout->addWidget(guessButton);
        footerLayout->addWidget(resetButton);
        footerLayout->addWidget(aboutButton);
        mainLayout->addLayout(footerLayout, 0);    
        // ----- End footer.

        // Connect signal to slot
        connect(guessButton, &QPushButton::clicked,
                this, &Mastermind::guessButtonClicked);

        // Connect signal to slot
        connect(resetButton, &QPushButton::clicked,
                this, &Mastermind::resetButtonClicked);

        connect(aboutButton,
                &QPushButton::clicked,
                this,
                &Mastermind::aboutButtonClicked);
        
        addRow(row);
        ++row;
}


/**
 * @brief Event filter to handle mouse enter and key press events.
 * 
 * @param obj The object that received the event.
 * @param event The event that occurred.
 * @return true if the event is handled, false otherwise.
 */ 
bool Mastermind::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::Enter)
    {
        for(int i = 0; i < squares.size(); ++i)
        {
            for (int j = 0; j < COLUMNS; ++j)
            {
                if (obj == squares[i][j])
                {
                    squares[i][j]->setFocus(); // Set focus to the hovered square
                    hoveredPosition = {i, j}; // Store the position of the hovered square
                    break;
                }
            }
        }
    }
    else if (event->type() == QEvent::KeyPress)
    {
        QKeyEvent *ke = static_cast<QKeyEvent*>(event);

        if (ke->key() == Qt::Key_Up){

            updateSquare(
                squares[hoveredPosition.first][hoveredPosition.second], 
                ArrowDirection::Up  );
        } else if (ke->key() == Qt::Key_Down) {
            updateSquare(
                squares[hoveredPosition.first][hoveredPosition.second],
                ArrowDirection::Down);
        }
    }
    return QDialog::eventFilter(obj, event);
}

/**
 * @brief Slot that is called when the guess button is clicked.
 * It processes the current guesses and updates the game state.
 */
void Mastermind::guessButtonClicked()
{
    updateCurrentGuesses();
    if (isSecretCodeCorrect() && row > 0) {
        codeStr = "Congratulations! You've guessed the code!";
        headerMsg->setText(codeStr.c_str());
        deactivateLastRow();
    } else {
        if (row < MAX_ROWS) {
            addRow(row);
        }
        this->row++;
    }
}

/**
 * @brief Slot that is called when the reset button is clicked.
 * It resets the game state and user interface to start a new game.
 */
void Mastermind::resetButtonClicked()
{
    resetUI();
}  

void Mastermind::aboutButtonClicked()
{
    showInstructionsDialog();
}

/**
 * @brief Resets the user interface and game state to start a new game.
 */
void Mastermind::resetUI()
{   
    
    row = 0;
    squares.clear();
    Utility::clearWidget(gridAreaContainerWidget);        
    for (int i = 0; i < COLUMNS; ++i)
    {
        currentGuesses[i]->setColor(Qt::white);
    }
    keyColors = getRandomCodes();   
    headerMsg->setText("Try to guess the code.");
    hoveredPosition = {0, 0}; // Reset hovered position
    gridLayout->update();
    if(secretCodeLayout){
        secretCodeLayout->update();
    } 
    addRow(row);
    ++row;
}

/**
 * @brief Deactivates the last row of color squares in the grid layout.
 *        This is used to prevent further interaction with the previous guess.
 */
void Mastermind::deactivateLastRow()
{
    if (!squares.empty())
    {
        auto& lastRow = squares.back();
        for (int col = 0; col < COLUMNS; ++col)
        {
            lastRow[col]->setActive(false);
            lastRow[col]->setOpacity(0.5f); // Set opacity to half for inactive squares
        }
    }
}

/**
 * @brief Adds a new row of color squares to the grid layout.
 * @param row The row index where the new row will be added.
 */
void Mastermind::addRow(int row)
{
    std::array<ColorSquare*, COLUMNS> newRow{};

    for (int col = 0; col < COLUMNS; ++col)
    {
        newRow[col] =
            new ColorSquare(colors[0],
                            gridLayout->parentWidget(),
                            this,
                            true); // Set is_active to true for the new row
        // Qt will take ownership of the widget, so we don't need to manage its memory manually!
        gridLayout->addWidget(newRow[col], row, col);
        gridAreaContainerWidget->adjustSize();
    }
    deactivateLastRow(); // Deactivate the previous row
    squares.push_back(newRow);     
}


/**
 * @brief Initializes the current guesses with ColorSquare widgets.
 * @param layout The layout where the ColorSquare widgets will be added.
 */
void Mastermind::initializeCurrrentGuesses(QHBoxLayout *layout){
    if(layout){ 

        for (int i = 0; i < COLUMNS; ++i)
        {
            currentGuesses[i] =
                new ColorSquare(Qt::white, layout->parentWidget(), this);
            // Qt will take ownership of the widget, so we don't need to manage its memory manually!
            layout->addWidget(currentGuesses[i]);
        }
    }
}

/**
 * @brief Updates the color of a ColorSquare based on the arrow key direction.
 * @param square The ColorSquare to be updated.
 * @param direction The direction of the arrow key press (Up or Down).
 */
void Mastermind::updateSquare(ColorSquare *square, ArrowDirection direction)
{
    if(square == nullptr || !square->isActive()) return; 
    QColor currentColor = square->color();
    int nextColorIndex = 0;
    for(int i = 0; i < MAX_COLORS; ++i)
    {
        if (currentColor == colors[i])
        {
            if(direction == ArrowDirection::Up)
                nextColorIndex = (i + 1) % MAX_COLORS; // Wrap around to the first color if at the end
            else if(direction == ArrowDirection::Down)
                nextColorIndex = (i - 1 + MAX_COLORS) % MAX_COLORS; // +MAX_COLORS to handle negative wrap-around 
            square->setColor(colors[nextColorIndex]);
            break;
        }
    }
}


/**
 * @brief Generates a random array of colors for the secret code.
 * @return An array of QColor objects representing the random secret code.
 */
std::array<QColor, Mastermind::COLUMNS> Mastermind::getRandomCodes()
{
    std::array<QColor, COLUMNS> randomColors;

    auto code = Utility::getRandomArray<COLUMNS>(0, MAX_COLORS - 1); // Generate random indices for colors

    for (int i = 0; i < COLUMNS; ++i)
    {
        randomColors[i] = colors[code[i]];
    }

    return randomColors;
}

/**
 * @brief Updates the current guesses based on the user's input.
 *        This method is called when the user makes a guess.
 */
void Mastermind::updateCurrentGuesses(){

        if (!squares.empty() && !currentGuesses.empty())
        {
            auto& lastRow = squares.back();

            for (int col = 0; col < COLUMNS; ++col)
            {
                QColor currentColor = lastRow[col]->color();

                if (currentColor == keyColors[col])
                    currentGuesses[col]->setColor(Qt::black);
                else
                    currentGuesses[col]->setColor(Qt::white);
            }
        }
}

/**
 * @brief Checks if the last row of guesses matches the secret code.
 * @return true if the last row of guesses is correct, false otherwise.
 */
bool Mastermind::isSecretCodeCorrect() {

    if (!squares.empty())
    {
        auto& lastRow = squares.back();

        for (int col = 0; col < COLUMNS; ++col)
        {
            if (lastRow[col]->color() != keyColors[col])
                return false;
        }
    }

    return true;
}

/**
 * @brief Loads the instructions for the game from a text file.
 * @return A QString containing the instructions text.
 */
QString Mastermind::loadInstructions() const
{
    //QString filePath = QCoreApplication::applicationDirPath() + "/instructions.txt";
    //QFile file(filePath);    // Qt Resource (recommended)
    QFile file(":/data/instructions.txt");    // Qt Resource (recommended)

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return "Unable to load instructions.";

    QTextStream in(&file);
    return in.readAll();
}

/**
 * @brief Displays a dialog with instructions for playing the game.
 */
void Mastermind::showInstructionsDialog()
{
    QDialog dialog(this);
    dialog.setWindowTitle("How to Play");
    dialog.resize(500, 450);

    auto *layout = new QVBoxLayout(&dialog);

    auto *text = new QTextEdit;
    text->setReadOnly(true);
    text->setPlainText(loadInstructions());

    layout->addWidget(text);

    auto *buttons =
        new QDialogButtonBox(QDialogButtonBox::Ok);

    connect(buttons,
            &QDialogButtonBox::accepted,
            &dialog,
            &QDialog::accept);

    layout->addWidget(buttons);

    dialog.exec();
}