#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QStackedWidget>
#include <QMessageBox>
#include <QFrame>
#include <QFont>
#include <QDateTime>
#include <QListWidget>
#include <QListWidgetItem>
#include <QDoubleValidator>
#include <QGraphicsDropShadowEffect>
#include <QSpacerItem>
#include <QTimer>
#include <QString>


class ATM
{
private:

    QString accountNumber;
    QString pin;
    QString customerName;

    double balance;

    QList<QString> transactions;

public:

    ATM()
    {
        accountNumber = "123456789";
        pin = "1234";
        customerName = "Umang";

        balance = 10000.00;

        transactions.append("Account opened +₹10,000");
    }

    bool login(const QString &account,
               const QString &userPin)
    {
        return account == accountNumber &&
               userPin == pin;
    }

    QString getName() const
    {
        return customerName;
    }

    QString getAccountNumber() const
    {
        return accountNumber;
    }

    double getBalance() const
    {
        return balance;
    }

    QList<QString> getTransactions() const
    {
        return transactions;
    }

    bool withdraw(double amount)
    {
        if (amount <= 0)
            return false;

        if (amount > balance)
            return false;

        balance -= amount;

        transactions.prepend(
            QString("Withdraw          -₹%1")
                .arg(amount, 0, 'f', 2)
            );

        return true;
    }

    bool deposit(double amount)
    {
        if (amount <= 0)
            return false;

        balance += amount;

        transactions.prepend(
            QString("Deposit           +₹%1")
                .arg(amount, 0, 'f', 2)
            );

        return true;
    }
};


// ============================================================
// MAIN ATM WINDOW
// ============================================================

class ATMWindow : public QWidget
{
private:

    ATM atm;

    QStackedWidget *pages;

    // LOGIN
    QLineEdit *accountInput;
    QLineEdit *pinInput;

    // DASHBOARD
    QLabel *welcomeLabel;
    QLabel *balanceLabel;
    QLabel *accountLabel;
    QLabel *dateTimeLabel;

    QListWidget *transactionList;

    // TRANSACTION
    QLineEdit *amountInput;

    // Current operation
    QString currentOperation;


public:

    ATMWindow(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setWindowTitle("GEHU ATM Banking");

        resize(1100, 700);

        setMinimumSize(900, 600);

        pages = new QStackedWidget(this);

        createLoginPage();
        createDashboardPage();
        createTransactionPage();

        QVBoxLayout *mainLayout =
            new QVBoxLayout(this);

        mainLayout->setContentsMargins(0, 0, 0, 0);

        mainLayout->addWidget(pages);

        setLayout(mainLayout);

        applyStyle();

        pages->setCurrentIndex(0);

        // Clock
        QTimer *timer = new QTimer(this);

        connect(
            timer,
            &QTimer::timeout,
            this,
            &ATMWindow::updateDateTime
            );

        timer->start(1000);
    }


    // ============================================================
    // HELPER - SHADOW
    // ============================================================

private:

    void addShadow(QWidget *widget)
    {
        QGraphicsDropShadowEffect *shadow =
            new QGraphicsDropShadowEffect(widget);

        shadow->setBlurRadius(25);

        shadow->setOffset(0, 8);

        shadow->setColor(
            QColor(0, 0, 0, 80)
            );

        widget->setGraphicsEffect(shadow);
    }


    // ============================================================
    // LOGIN PAGE
    // ============================================================

    void createLoginPage()
    {
        QWidget *page = new QWidget();

        QHBoxLayout *mainLayout =
            new QHBoxLayout(page);

        mainLayout->setContentsMargins(
            50, 40, 50, 40
            );

        mainLayout->setSpacing(40);


        // ---------------- LEFT SIDE ----------------

        QFrame *leftPanel = new QFrame();

        leftPanel->setObjectName("loginLeft");

        QVBoxLayout *leftLayout =
            new QVBoxLayout(leftPanel);

        leftLayout->setContentsMargins(
            50, 50, 50, 50
            );


        QLabel *logo =
            new QLabel("GEHU");

        logo->setObjectName("logo");


        QLabel *bank =
            new QLabel("SMART BANKING");

        bank->setObjectName("bankText");


        QLabel *description =
            new QLabel(
        "Don't share your OTP and ATM pin.\n"
                          "सावधान रहे सतर्क रहे \n"
        "RBI"
                );

        description->setObjectName(
            "loginDescription"
            );


        QLabel *secure =
            new QLabel(
                "🔒  Secure • Fast • Reliable"
                );

        secure->setObjectName(
            "secureText"
            );


        leftLayout->addWidget(logo);

        leftLayout->addWidget(bank);

        leftLayout->addStretch();

        leftLayout->addWidget(description);

        leftLayout->addSpacing(25);

        leftLayout->addWidget(secure);

        leftLayout->addStretch();


        // ---------------- RIGHT SIDE ----------------

        QFrame *loginCard = new QFrame();

        loginCard->setObjectName("loginCard");

        addShadow(loginCard);


        QVBoxLayout *loginLayout =
            new QVBoxLayout(loginCard);

        loginLayout->setContentsMargins(
            50, 45, 50, 45
            );


        QLabel *title =
            new QLabel("Welcome Back");

        title->setObjectName(
            "loginTitle"
            );


        QLabel *subtitle =
            new QLabel(
                "Login to access your account"
                );

        subtitle->setObjectName(
            "loginSubtitle"
            );


        QLabel *accountText =
            new QLabel("ACCOUNT NUMBER");


        accountInput =
            new QLineEdit();

        accountInput->setPlaceholderText(
            "Enter account number"
            );


        QLabel *pinText =
            new QLabel("PIN");


        pinInput =
            new QLineEdit();

        pinInput->setPlaceholderText(
            "Enter 4-digit PIN"
            );

        pinInput->setEchoMode(
            QLineEdit::Password
            );


        QPushButton *loginButton =
            new QPushButton("LOGIN  →");

        loginButton->setObjectName(
            "primaryButton"
            );


        QLabel *demo =
            new QLabel(
                "Demo Account\n"
                "Account: 123456789\n"
                "PIN: 1234"
                );

        demo->setObjectName(
            "demoText"
            );

        demo->setAlignment(
            Qt::AlignCenter
            );


        loginLayout->addWidget(title);

        loginLayout->addWidget(subtitle);

        loginLayout->addSpacing(35);

        loginLayout->addWidget(accountText);

        loginLayout->addWidget(accountInput);

        loginLayout->addSpacing(15);

        loginLayout->addWidget(pinText);

        loginLayout->addWidget(pinInput);

        loginLayout->addSpacing(25);

        loginLayout->addWidget(loginButton);

        loginLayout->addSpacing(20);

        loginLayout->addWidget(demo);

        loginLayout->addStretch();


        mainLayout->addWidget(
            leftPanel,
            1
            );

        mainLayout->addWidget(
            loginCard,
            1
            );


        pages->addWidget(page);


        connect(
            loginButton,
            &QPushButton::clicked,
            this,
            &ATMWindow::login
            );


        connect(
            pinInput,
            &QLineEdit::returnPressed,
            this,
            &ATMWindow::login
            );
    }


    // ============================================================
    // DASHBOARD
    // ============================================================

    void createDashboardPage()
    {
        QWidget *page = new QWidget();

        QHBoxLayout *mainLayout =
            new QHBoxLayout(page);

        mainLayout->setContentsMargins(
            25, 25, 25, 25
            );

        mainLayout->setSpacing(20);



        QFrame *sidebar =
            new QFrame();

        sidebar->setObjectName(
            "sidebar"
            );

        sidebar->setFixedWidth(220);


        QVBoxLayout *sideLayout =
            new QVBoxLayout(sidebar);

        sideLayout->setContentsMargins(
            20, 30, 20, 25
            );


        QLabel *sideLogo =
            new QLabel("GEHU");

        sideLogo->setObjectName(
            "sideLogo"
            );


        QLabel *sideBank =
            new QLabel("SMART BANK");

        sideBank->setObjectName(
            "sideBank"
            );


        sideLayout->addWidget(sideLogo);

        sideLayout->addWidget(sideBank);

        sideLayout->addSpacing(50);


        QPushButton *homeButton =
            createSideButton(
                "⌂   Dashboard"
                );

        QPushButton *balanceButton =
            createSideButton(
                "◉   Balance"
                );

        QPushButton *historyButton =
            createSideButton(
                "☷   Transactions"
                );


        sideLayout->addWidget(homeButton);

        sideLayout->addWidget(balanceButton);

        sideLayout->addWidget(historyButton);


        sideLayout->addStretch();


        QPushButton *logoutButton =
            createSideButton(
                "⇥   Logout"
                );

        logoutButton->setObjectName(
            "logoutButton"
            );


        sideLayout->addWidget(
            logoutButton
            );


        // ====================================================
        // MAIN CONTENT
        // ====================================================

        QWidget *content =
            new QWidget();


        QVBoxLayout *contentLayout =
            new QVBoxLayout(content);


        // HEADER

        QHBoxLayout *header =
            new QHBoxLayout();


        QVBoxLayout *welcomeBox =
            new QVBoxLayout();


        welcomeLabel =
            new QLabel(
                "Good afternoon, Umang 👋"
                );

        welcomeLabel->setObjectName(
            "welcomeTitle"
            );


        QLabel *welcomeSub =
            new QLabel(
                "Here's your account overview"
                );

        welcomeSub->setObjectName(
            "welcomeSub"
            );


        welcomeBox->addWidget(
            welcomeLabel
            );

        welcomeBox->addWidget(
            welcomeSub
            );


        dateTimeLabel =
            new QLabel();

        dateTimeLabel->setObjectName(
            "dateTime"
            );

        dateTimeLabel->setAlignment(
            Qt::AlignRight
            );


        header->addLayout(
            welcomeBox
            );

        header->addStretch();

        header->addWidget(
            dateTimeLabel
            );


        contentLayout->addLayout(
            header
            );


        contentLayout->addSpacing(20);


        // ====================================================
        // BALANCE CARD
        // ====================================================

        QFrame *balanceCard =
            new QFrame();

        balanceCard->setObjectName(
            "balanceCard"
            );

        addShadow(balanceCard);


        QVBoxLayout *balanceLayout =
            new QVBoxLayout(
                balanceCard
                );

        balanceLayout->setContentsMargins(
            30, 25, 30, 25
            );


        QHBoxLayout *balanceTop =
            new QHBoxLayout();


        QLabel *balanceTitle =
            new QLabel(
                "TOTAL AVAILABLE BALANCE"
                );

        balanceTitle->setObjectName(
            "balanceTitle"
            );


        QLabel *cardIcon =
            new QLabel("💳");

        cardIcon->setObjectName(
            "cardIcon"
            );


        balanceTop->addWidget(
            balanceTitle
            );

        balanceTop->addStretch();

        balanceTop->addWidget(
            cardIcon
            );


        balanceLabel =
            new QLabel(
                "₹ 10,000.00"
                );

        balanceLabel->setObjectName(
            "bigBalance"
            );


        accountLabel =
            new QLabel(
                "Account •••• 6789"
                );

        accountLabel->setObjectName(
            "accountSmall"
            );


        balanceLayout->addLayout(
            balanceTop
            );

        balanceLayout->addSpacing(10);

        balanceLayout->addWidget(
            balanceLabel
            );

        balanceLayout->addWidget(
            accountLabel
            );


        contentLayout->addWidget(
            balanceCard
            );


        contentLayout->addSpacing(20);


        // ====================================================
        // QUICK ACTIONS
        // ====================================================

        QLabel *quickTitle =
            new QLabel(
                "Quick Actions"
                );

        quickTitle->setObjectName(
            "sectionTitle"
            );


        contentLayout->addWidget(
            quickTitle
            );


        QGridLayout *actions =
            new QGridLayout();

        actions->setSpacing(15);


        QPushButton *withdraw =
            createActionButton(
                "💸",
                "Withdraw",
                "Take out cash"
                );


        QPushButton *deposit =
            createActionButton(
                "💰",
                "Deposit",
                "Add money"
                );


        QPushButton *balance =
            createActionButton(
                "📊",
                "Balance",
                "Check balance"
                );


        QPushButton *history =
            createActionButton(
                "📋",
                "History",
                "View transactions"
                );


        actions->addWidget(
            withdraw,
            0,
            0
            );

        actions->addWidget(
            deposit,
            0,
            1
            );

        actions->addWidget(
            balance,
            0,
            2
            );

        actions->addWidget(
            history,
            0,
            3
            );


        contentLayout->addLayout(
            actions
            );


        contentLayout->addSpacing(20);


        // ====================================================
        // TRANSACTION HISTORY
        // ====================================================

        QLabel *historyTitle =
            new QLabel(
                "Recent Transactions"
                );

        historyTitle->setObjectName(
            "sectionTitle"
            );


        contentLayout->addWidget(
            historyTitle
            );


        transactionList =
            new QListWidget();


        transactionList->setObjectName(
            "transactionList"
            );


        transactionList->setMaximumHeight(
            150
            );


        contentLayout->addWidget(
            transactionList
            );


        contentLayout->addStretch();


        mainLayout->addWidget(
            sidebar
            );

        mainLayout->addWidget(
            content
            );


        pages->addWidget(page);


        // Connections

        connect(
            withdraw,
            &QPushButton::clicked,
            this,
            &ATMWindow::showWithdraw
            );


        connect(
            deposit,
            &QPushButton::clicked,
            this,
            &ATMWindow::showDeposit
            );


        connect(
            balance,
            &QPushButton::clicked,
            this,
            &ATMWindow::showBalance
            );


        connect(
            history,
            &QPushButton::clicked,
            this,
            &ATMWindow::showHistory
            );


        connect(
            balanceButton,
            &QPushButton::clicked,
            this,
            &ATMWindow::showBalance
            );


        connect(
            historyButton,
            &QPushButton::clicked,
            this,
            &ATMWindow::showHistory
            );


        connect(
            homeButton,
            &QPushButton::clicked,
            this,
            [this]()
            {
                pages->setCurrentIndex(1);
            }
            );


        connect(
            logoutButton,
            &QPushButton::clicked,
            this,
            &ATMWindow::logout
            );
    }


    // ============================================================
    // SIDE BUTTON
    // ============================================================

    QPushButton *createSideButton(
        const QString &text
        )
    {
        QPushButton *button =
            new QPushButton(text);

        button->setObjectName(
            "sideButton"
            );

        button->setMinimumHeight(
            48
            );

        button->setCursor(
            Qt::PointingHandCursor
            );

        return button;
    }


    // ============================================================
    // ACTION BUTTON
    // ============================================================

    QPushButton *createActionButton(
        const QString &icon,
        const QString &title,
        const QString &subtitle
        )
    {
        QPushButton *button =
            new QPushButton();


        button->setObjectName(
            "actionButton"
            );


        button->setMinimumHeight(
            100
            );


        button->setCursor(
            Qt::PointingHandCursor
            );


        button->setText(
            icon + "\n\n" +
            title + "\n" +
            subtitle
            );


        return button;
    }


    // ============================================================
    // TRANSACTION PAGE
    // ============================================================

    void createTransactionPage()
    {
        QWidget *page =
            new QWidget();


        QVBoxLayout *layout =
            new QVBoxLayout(page);


        layout->setContentsMargins(
            100, 50, 100, 50
            );


        QPushButton *back =
            new QPushButton(
                "←  Back to Dashboard"
                );


        back->setObjectName(
            "backButton"
            );


        layout->addWidget(
            back
            );


        QLabel *title =
            new QLabel(
                "Enter Transaction Amount"
                );


        title->setObjectName(
            "transactionTitle"
            );


        title->setAlignment(
            Qt::AlignCenter
            );


        QLabel *operation =
            new QLabel(
                "WITHDRAW"
                );


        operation->setObjectName(
            "operationLabel"
            );


        operation->setAlignment(
            Qt::AlignCenter
            );


        amountInput =
            new QLineEdit();


        amountInput->setObjectName(
            "amountInput"
            );


        amountInput->setPlaceholderText(
            "₹ 0.00"
            );


        amountInput->setAlignment(
            Qt::AlignCenter
            );


        amountInput->setValidator(
            new QDoubleValidator(
                0,
                1000000,
                2,
                amountInput
                )
            );


        layout->addStretch();


        layout->addWidget(
            title
            );


        layout->addSpacing(10);


        layout->addWidget(
            operation
            );


        layout->addSpacing(30);


        layout->addWidget(
            amountInput
            );


        layout->addSpacing(25);


        // Quick amount buttons

        QHBoxLayout *quick =
            new QHBoxLayout();


        QStringList amounts =
            {
                "₹500",
                "₹1000",
                "₹2000",
                "₹5000"
            };


        for (const QString &value :
             amounts)
        {
            QPushButton *button =
                new QPushButton(value);


            button->setObjectName(
                "quickButton"
                );


            quick->addWidget(
                button
                );


            connect(
                button,
                &QPushButton::clicked,
                this,
                [this, value]()
                {
                    QString number =
                        value;

                    number.remove("₹");

                    amountInput->setText(
                        number
                        );
                }
                );
        }


        layout->addLayout(
            quick
            );


        layout->addSpacing(25);


        QPushButton *confirm =
            new QPushButton(
                "CONFIRM TRANSACTION  ✓"
                );


        confirm->setObjectName(
            "primaryButton"
            );


        layout->addWidget(
            confirm
            );


        layout->addStretch();


        pages->addWidget(page);


        connect(
            confirm,
            &QPushButton::clicked,
            this,
            &ATMWindow::processTransaction
            );


        connect(
            back,
            &QPushButton::clicked,
            this,
            [this]()
            {
                pages->setCurrentIndex(1);
            }
            );
    }


    // ============================================================
    // LOGIN
    // ============================================================

    void login()
    {
        QString account =
            accountInput->text();

        QString pin =
            pinInput->text();


        if (atm.login(account, pin))
        {
            updateDashboard();

            pages->setCurrentIndex(1);

            accountInput->clear();

            pinInput->clear();


            QMessageBox::information(
                this,
                "Welcome",
                "Login successful!\n\n"
                "Welcome to GEHU Smart Banking."
                );
        }
        else
        {
            QMessageBox::warning(
                this,
                "Login Failed",
                "Incorrect account number or PIN."
                );
        }
    }


    // ============================================================
    // WITHDRAW
    // ============================================================

    void showWithdraw()
    {
        currentOperation = "WITHDRAW";

        amountInput->clear();

        pages->setCurrentIndex(2);

        updateTransactionPage();
    }


    // ============================================================
    // DEPOSIT
    // ============================================================

    void showDeposit()
    {
        currentOperation = "DEPOSIT";

        amountInput->clear();

        pages->setCurrentIndex(2);

        updateTransactionPage();
    }


    // ============================================================
    // TRANSACTION PAGE UPDATE
    // ============================================================

    void updateTransactionPage()
    {
        QLabel *operationLabel =
            findChild<QLabel *>(
                "operationLabel"
                );


        if (operationLabel)
        {
            operationLabel->setText(
                currentOperation
                );
        }
    }


    // ============================================================
    // PROCESS TRANSACTION
    // ============================================================

    void processTransaction()
    {
        double amount =
            amountInput->text().toDouble();


        if (amount <= 0)
        {
            QMessageBox::warning(
                this,
                "Invalid Amount",
                "Please enter a valid amount."
                );

            return;
        }


        if (currentOperation ==
            "WITHDRAW")
        {
            if (amount >
                atm.getBalance())
            {
                QMessageBox::warning(
                    this,
                    "Insufficient Balance",
                    "You don't have enough money."
                    );

                return;
            }


            if (atm.withdraw(amount))
            {
                QMessageBox::information(
                    this,
                    "Transaction Successful",
                    QString(
                        "₹%1 withdrawn successfully.\n\n"
                        "Remaining balance: ₹%2"
                        )
                        .arg(
                            amount,
                            0,
                            'f',
                            2
                            )
                        .arg(
                            atm.getBalance(),
                            0,
                            'f',
                            2
                            )
                    );
            }
        }


        else if (
            currentOperation ==
            "DEPOSIT")
        {
            if (atm.deposit(amount))
            {
                QMessageBox::information(
                    this,
                    "Transaction Successful",
                    QString(
                        "₹%1 deposited successfully.\n\n"
                        "New balance: ₹%2"
                        )
                        .arg(
                            amount,
                            0,
                            'f',
                            2
                            )
                        .arg(
                            atm.getBalance(),
                            0,
                            'f',
                            2
                            )
                    );
            }
        }


        updateDashboard();

        pages->setCurrentIndex(1);

        amountInput->clear();
    }


    // ============================================================
    // BALANCE
    // ============================================================

    void showBalance()
    {
        updateDashboard();

        QMessageBox::information(
            this,
            "Current Balance",
            QString(
                "Available Balance\n\n"
                "₹ %1"
                )
                .arg(
                    atm.getBalance(),
                    0,
                    'f',
                    2
                    )
            );
    }


    // ============================================================
    // HISTORY
    // ============================================================

    void showHistory()
    {
        updateDashboard();

        transactionList->setFocus();

        QMessageBox::information(
            this,
            "Transaction History",
            "Your recent transactions are "
            "shown on the dashboard."
            );
    }


    // ============================================================
    // UPDATE DASHBOARD
    // ============================================================

    void updateDashboard()
    {
        balanceLabel->setText(
            QString("₹ %1")
                .arg(
                    atm.getBalance(),
                    0,
                    'f',
                    2
                    )
            );


        welcomeLabel->setText(
            QString(
                "Good afternoon, %1 👋"
                )
                .arg(
                    atm.getName()
                    )
            );


        accountLabel->setText(
            QString(
                "Account •••• %1"
                )
                .arg(
                    atm.getAccountNumber()
                        .right(4)
                    )
            );


        transactionList->clear();


        QList<QString> list =
            atm.getTransactions();


        for (const QString &transaction :
             list)
        {
            QListWidgetItem *item =
                new QListWidgetItem(
                    "  " + transaction
                    );


            transactionList->addItem(
                item
                );
        }
    }


    // ============================================================
    // CLOCK
    // ============================================================

    void updateDateTime()
    {
        QString time =
            QDateTime::currentDateTime()
                .toString(
                    "ddd, dd MMM yyyy  |  hh:mm:ss AP"
                    );


        if (dateTimeLabel)
        {
            dateTimeLabel->setText(
                time
                );
        }
    }


    // ============================================================
    // LOGOUT
    // ============================================================

    void logout()
    {
        QMessageBox::information(
            this,
            "Logged Out",
            "You have been securely logged out."
            );


        pages->setCurrentIndex(0);
    }


    // ============================================================
    // STYLE
    // ============================================================

    void applyStyle()
    {
        setStyleSheet(R"(

        /* =================================================
           GLOBAL
           ================================================= */

        QWidget {
            background-color: #0b1220;
            color: #e5e7eb;
            font-family: "Segoe UI";
            font-size: 14px;
        }


        /* =================================================
           LOGIN
           ================================================= */

        #loginLeft {
            background-color: #111c32;
            border-radius: 25px;
        }


        #loginCard {
            background-color: #17233a;
            border-radius: 25px;
        }


        #logo {
            color: #4f9cff;
            font-size: 38px;
            font-weight: bold;
        }


        #bankText {
            color: #8da2c0;
            font-size: 13px;
            letter-spacing: 3px;
        }


        #loginDescription {
            color: white;
            font-size: 34px;
            font-weight: bold;
            line-height: 1.3;
        }


        #secureText {
            color: #55d68b;
            font-size: 15px;
        }


        #loginTitle {
            color: white;
            font-size: 30px;
            font-weight: bold;
        }


        #loginSubtitle {
            color: #91a1bb;
            font-size: 14px;
        }


        #demoText {
            color: #7183a1;
            background-color: #111c32;
            border-radius: 10px;
            padding: 12px;
        }


        /* =================================================
           INPUTS
           ================================================= */

        QLineEdit {
            background-color: #0e182b;
            color: white;
            border: 1px solid #2c3c57;
            border-radius: 10px;
            padding: 14px;
            font-size: 15px;
        }


        QLineEdit:focus {
            border: 2px solid #4f9cff;
        }


        /* =================================================
           PRIMARY BUTTON
           ================================================= */

        #primaryButton {
            background-color: #367ff5;
            color: white;
            border: none;
            border-radius: 10px;
            padding: 15px;
            font-size: 15px;
            font-weight: bold;
        }


        #primaryButton:hover {
            background-color: #4b91ff;
        }


        #primaryButton:pressed {
            background-color: #286bd2;
        }


        /* =================================================
           SIDEBAR
           ================================================= */

        #sidebar {
            background-color: #111c32;
            border-radius: 18px;
        }


        #sideLogo {
            color: #4f9cff;
            font-size: 25px;
            font-weight: bold;
        }


        #sideBank {
            color: #667895;
            font-size: 10px;
            letter-spacing: 2px;
        }


        #sideButton {
            background-color: transparent;
            color: #8292ac;
            border: none;
            border-radius: 10px;
            text-align: left;
            padding-left: 15px;
            font-size: 14px;
        }


        #sideButton:hover {
            background-color: #1d2c47;
            color: white;
        }


        #logoutButton {
            color: #ff7373;
        }


        #logoutButton:hover {
            background-color: #39212b;
            color: #ff8a8a;
        }


        /* =================================================
           DASHBOARD
           ================================================= */

        #welcomeTitle {
            color: white;
            font-size: 25px;
            font-weight: bold;
        }


        #welcomeSub {
            color: #7789a5;
            font-size: 13px;
        }


        #dateTime {
            color: #7386a4;
            font-size: 12px;
        }


        #balanceCard {
            background-color: #172b4d;
            border: 1px solid #263e62;
            border-radius: 18px;
        }


        #balanceTitle {
            color: #8da6c7;
            font-size: 12px;
            font-weight: bold;
            letter-spacing: 1px;
        }


        #cardIcon {
            font-size: 30px;
        }


        #bigBalance {
            color: white;
            font-size: 34px;
            font-weight: bold;
        }


        #accountSmall {
            color: #7890b2;
            font-size: 12px;
        }


        #sectionTitle {
            color: white;
            font-size: 17px;
            font-weight: bold;
        }


        /* =================================================
           ACTION BUTTONS
           ================================================= */

        #actionButton {
            background-color: #17233a;
            color: white;
            border: 1px solid #263752;
            border-radius: 14px;
            font-size: 13px;
        }


        #actionButton:hover {
            background-color: #203451;
            border: 1px solid #367ff5;
        }


        #actionButton:pressed {
            background-color: #152941;
        }


        /* =================================================
           TRANSACTIONS
           ================================================= */

        #transactionList {
            background-color: #111c32;
            border: 1px solid #263752;
            border-radius: 12px;
            color: #aebbd0;
            padding: 5px;
        }


        #transactionList::item {
            padding: 10px;
            border-bottom: 1px solid #223149;
        }


        #transactionList::item:hover {
            background-color: #1c2b44;
        }


        /* =================================================
           TRANSACTION PAGE
           ================================================= */

        #transactionTitle {
            color: white;
            font-size: 28px;
            font-weight: bold;
        }


        #operationLabel {
            color: #4f9cff;
            font-size: 13px;
            font-weight: bold;
            letter-spacing: 2px;
        }


        #amountInput {
            background-color: #111c32;
            border: 2px solid #2e4261;
            border-radius: 15px;
            color: white;
            font-size: 32px;
            padding: 20px;
        }


        #amountInput:focus {
            border: 2px solid #4f9cff;
        }


        #quickButton {
            background-color: #17233a;
            color: #9fb1ca;
            border: 1px solid #2d405d;
            border-radius: 9px;
            padding: 12px;
        }


        #quickButton:hover {
            background-color: #233653;
            color: white;
            border: 1px solid #4f9cff;
        }


        #backButton {
            background-color: transparent;
            color: #8092ae;
            border: none;
            text-align: left;
            font-size: 14px;
        }


        #backButton:hover {
            color: white;
        }




        QMessageBox {
            background-color: #17233a;
        }


        QMessageBox QLabel {
            color: white;
        }


        QMessageBox QPushButton {
            background-color: #367ff5;
            color: white;
            border-radius: 7px;
            padding: 8px 20px;
        }


        )");
    }
};




int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QApplication::setApplicationName(
        "GEHU ATM"
        );

    QApplication::setOrganizationName(
        "GEHU Banking"
        );

    ATMWindow window;

    window.show();

    return app.exec();
}