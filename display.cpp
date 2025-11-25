#include "display.h"
#include "ui_display.h"

Display::Display(QWidget *parent)
    : QMainWindow(parent)
{
    this->setWindowTitle("Bartender Maniaaaaa");
    this->setMinimumSize(1000, 600);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout *mainLayout = new QHBoxLayout(central);

    // ============================================================
    // LEFT SIDE
    // ============================================================
    QVBoxLayout *leftSide = new QVBoxLayout();
    mainLayout->addLayout(leftSide, 2); // left size is 2/3 width

    QLabel *workStationLabel = new QLabel("Work Station");
    leftSide->addWidget(workStationLabel);

    // WORK STATION
    barScene = new QGraphicsScene(this);
    barView = new QGraphicsView(barScene);
    barView->setMinimumSize(150, 150);
    barView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    barView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    barView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    barView->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    leftSide->addWidget(barView);

    // BACKGROUND
    bgItem = new QGraphicsPixmapItem(QPixmap(":/backgrounds/barViewEmpty.png"));
    barScene->addItem(bgItem);
    bgItem->setZValue(0);
    bgItem->setPos(0, 0);

    // INTERACTIVE BOTTLES
    int x = 20;
    int spacing = 100;
    int bottleY = 300;

    for (auto spirit : SpiritImages.keys()) {
        QString path = SpiritImages[spirit];
        QPixmap pix(path);

        if (!pix.isNull()) {

            QPointF pos(x, bottleY);

            BottleItem *bottle = new BottleItem(pix.scaled(80, 160, Qt::KeepAspectRatio), pos);

            bottle->setData(0, static_cast<int>(spirit)); // store Spirit enum
            bottle->setToolTip(SpiritNames[spirit]);
            bottle->setZValue(1);
            bottle->setPos(pos);

            barScene->addItem(bottle);

            x += spacing;
        }
    }

    // LABEL
    QLabel *ingredientsLabel = new QLabel("Ingredients");
    leftSide->addWidget(ingredientsLabel);

    // INGREDIENTS BOX
    QToolBox *ingredientsBox = new QToolBox();
    ingredientsBox->setMinimumSize(300, 300);
    ingredientsBox->setMaximumHeight(450);
    ingredientsBox->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    leftSide->addWidget(ingredientsBox, 1);

    // ====== PAGES ======

    // ====== LIQUORS ======
    QWidget *liquorPage = new QWidget();
    QGridLayout *liquorLayout = new QGridLayout(liquorPage);
    liquorPage->setLayout(liquorLayout);

    liquorLayout->setHorizontalSpacing(10);
    liquorLayout->setVerticalSpacing(10);

    QStringList liquorNames = { "Vodka", "Tequila", "Gin", "Whiskey" };

    int sliderMinWidth = 120;
    int sliderHeight   = 20;

    int lrow = 0, lcol = 0;

    for (int i = 0; i < liquorNames.size(); i++)
    {
        QWidget *itemWidget = new QWidget();
        QVBoxLayout *itemLayout = new QVBoxLayout(itemWidget);

        itemLayout->setAlignment(Qt::AlignVCenter);
        itemLayout->setSpacing(6);

        QLabel *label = new QLabel(liquorNames[i]);
        label->setAlignment(Qt::AlignHCenter);
        itemLayout->addWidget(label);

        QSlider *slider = new QSlider(Qt::Horizontal);
        slider->setMinimum(0);
        slider->setMaximum(20);
        slider->setTickInterval(5);
        slider->setTickPosition(QSlider::TicksBelow);
        slider->setFixedHeight(sliderHeight);
        slider->setMinimumWidth(sliderMinWidth);
        slider->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        itemLayout->addWidget(slider);

        liquorLayout->addWidget(itemWidget, lrow, lcol, Qt::AlignCenter);
        lcol++;
    }
    ingredientsBox->addItem(liquorPage, "Liquors");


    // ======= MIXERS =======
    QWidget *mixersPage = new QWidget();
    QGridLayout *mixersLayout = new QGridLayout(mixersPage);
    mixersPage->setLayout(mixersLayout);

    mixersLayout->setHorizontalSpacing(10);
    mixersLayout->setVerticalSpacing(10);

    QStringList mixerNames = {
        "Club Soda", "Sprite", "Coca Cola", "Ginger Beer",
        "Cranberry Juice", "Orange Juice", "Grapefruit Juice", "Pineapple Juice"
    };

    int mrow = 0, mcol = 0;

    for (int i = 0; i < mixerNames.size(); i++)
    {
        QWidget *itemWidget = new QWidget();
        QVBoxLayout *itemLayout = new QVBoxLayout(itemWidget);

        itemLayout->setAlignment(Qt::AlignVCenter);
        itemLayout->setSpacing(6);

        QLabel *label = new QLabel(mixerNames[i]);
        label->setAlignment(Qt::AlignHCenter);
        itemLayout->addWidget(label);

        QSlider *slider = new QSlider(Qt::Horizontal);
        slider->setMinimum(0);
        slider->setMaximum(20);
        slider->setTickPosition(QSlider::TicksBelow);
        slider->setSingleStep(5);
        slider->setPageStep(5);
        slider->setFixedHeight(sliderHeight);
        slider->setMinimumWidth(sliderMinWidth);
        slider->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        itemLayout->addWidget(slider);

        mixersLayout->addWidget(itemWidget, mrow, mcol);
        mcol++;
        if (mcol == 4) { mcol = 0; mrow++; }
    }
    ingredientsBox->addItem(mixersPage, "Mixers");


    // ======= SWEETENERS =======
    QWidget *sweetenersPage = new QWidget();
    QGridLayout *sweetenersLayout = new QGridLayout(sweetenersPage);
    sweetenersPage->setLayout(sweetenersLayout);

    sweetenersLayout->setHorizontalSpacing(10);
    sweetenersLayout->setVerticalSpacing(10);

    QStringList sweetenersNames = {
        "Simple Syrup", "Grenadine", "Citrus Bitters",
        "Coffee", "Marashino", "Blue Curacal"
    };

    int srow = 0, scol = 0;

    for (int i = 0; i < sweetenersNames.size(); i++)
    {
        QWidget *itemWidget = new QWidget();
        QVBoxLayout *itemLayout = new QVBoxLayout(itemWidget);

        itemLayout->setAlignment(Qt::AlignVCenter);
        itemLayout->setSpacing(6);

        QLabel *label = new QLabel(sweetenersNames[i]);
        label->setAlignment(Qt::AlignHCenter);
        itemLayout->addWidget(label);

        QSlider *slider = new QSlider(Qt::Horizontal);
        slider->setMinimum(0);
        slider->setMaximum(20);
        slider->setTickPosition(QSlider::TicksBelow);
        slider->setSingleStep(5);
        slider->setPageStep(5);
        slider->setFixedHeight(sliderHeight);
        slider->setMinimumWidth(sliderMinWidth);
        slider->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        itemLayout->addWidget(slider);

        sweetenersLayout->addWidget(itemWidget, srow, scol);
        scol++;
        if (scol == 3) { scol = 0; srow++; }
    }
    ingredientsBox->addItem(sweetenersPage, "Sweeteners");

    // ====== GARNISHES ======
    QWidget *garnishesPage = new QWidget();
    QGridLayout *garnishesLayout = new QGridLayout(garnishesPage);
    garnishesPage->setLayout(garnishesLayout);

    QStringList garnishesNames = {
        "Orange Peel", "Lemon Peel", "Lime Slice", "Mint Leaf"
    };

    int grow = 0;
    int gcol = 0;

    for (int i = 0; i < garnishesNames.size(); i++)
    {
        QWidget *itemWidget = new QWidget();
        QVBoxLayout *itemLayout = new QVBoxLayout(itemWidget);

        itemLayout->setAlignment(Qt::AlignHCenter);

        QLabel *label = new QLabel(garnishesNames[i]);
        label->setAlignment(Qt::AlignCenter);
        itemLayout->addWidget(label);
        itemLayout->addSpacing(6);

        // CHECKBOX
        QCheckBox *check = new QCheckBox("Add");
        itemLayout->addWidget(check, 0, Qt::AlignHCenter);

        garnishesLayout->addWidget(itemWidget, grow, gcol, Qt::AlignCenter);

        gcol++;
    }
    ingredientsBox->addItem(garnishesPage, "Garnishes");


    // ============================================================
    // RIGHT SIDE
    // ============================================================
    QVBoxLayout *rightSide = new QVBoxLayout();
    mainLayout->addLayout(rightSide, 1);

    QLabel *customerName = new QLabel("Customer Name Goes Here");
    rightSide->addWidget(customerName);

    // ORDER BOX
    QTextEdit *orderTextArea = new QTextEdit();
    orderTextArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    rightSide->addWidget(orderTextArea, 2);

    // BUTTONS
    QPushButton *recipeButton = new QPushButton("Recipe Book");
    rightSide->addWidget(recipeButton);

    QSpacerItem *spacer = new QSpacerItem(
        50, 25, QSizePolicy::Minimum, QSizePolicy::Expanding);
    rightSide->addItem(spacer);

    QPushButton *mixButton = new QPushButton("Mix the Drink");
    rightSide->addWidget(mixButton);
    QPushButton *kickButton = new QPushButton("Kick Them Out!!!");
    rightSide->addWidget(kickButton);

    rightSide->addStretch(1);

    QPushButton *exitButton = new QPushButton("Exit Game");
    rightSide->addWidget(exitButton);


    // ============================================================
    // CONNECTIONS
    // ============================================================
    connect(exitButton, &QPushButton::clicked, this, &QMainWindow::close);

    // Resize after changes
    QTimer::singleShot(0, this, [this]() {
        this->resizeEvent(nullptr);
    });
}

Display::~Display()
{
    delete ui;
}

void Display::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    if (!bgItem || !barView || !barScene)
        return;

    QSize viewSize = barView->viewport()->size();

    // Background Resizing
    QPixmap bg(":/backgrounds/barViewEmpty.png");
    QPixmap scaled = bg.scaled(viewSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    bgItem->setPixmap(scaled);

    QPointF bgPos(
        (viewSize.width() - scaled.width()) / 2,
        (viewSize.height() - scaled.height()) / 2
    );
    bgItem->setPos(bgPos);

    barScene->setSceneRect(0, 0, viewSize.width(), viewSize.height());

    int x = 20;
    int spacing = 100;
    int bottleHeight = 160;

    for (BottleItem* bottle : bottles) {
        QPointF pos(x, bgPos.y() + scaled.height() - bottleHeight);
        bottle->setPos(pos);
        x+= spacing;
    }
}
