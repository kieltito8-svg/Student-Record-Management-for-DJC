#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QTableWidget>
#include <QCloseEvent>
#include <QDateTimeEdit>
#include <QTextDocument>
#include <QDate>
#include <QtPrintSupport/QPrintDialog>
#include <QtPrintSupport/QPrinter>
#include <vector>

#include "MainWindow.h"

MainWindow::MainWindow(const User& user,
                       StudentRecordManager& records,
                       LoginSystem& loginSystem,
                       QWidget *parent)
    : QMainWindow(parent),
      currentUser(user),
      recordManager(records),
      loginSystem(loginSystem) {

    setWindowTitle("Student Record Management System");
    resize(1050, 760);
    setMinimumSize(820, 650);

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *pageLayout = new QVBoxLayout(centralWidget);
    pageLayout->setContentsMargins(30, 26, 30, 18);
    pageLayout->setSpacing(18);

    QFrame *headerFrame = new QFrame(centralWidget);
    headerFrame->setObjectName("headerFrame");
    QHBoxLayout *headerLayout = new QHBoxLayout(headerFrame);
    headerLayout->setContentsMargins(18, 12, 14, 12);
    headerLayout->setSpacing(16);

    QVBoxLayout *headingLayout = new QVBoxLayout;
    QLabel *titleLabel = new QLabel("Student Record Management", headerFrame);
    titleLabel->setObjectName("pageTitle");
    QLabel *subtitleLabel = new QLabel(
        "Student information and academic records", headerFrame);
    subtitleLabel->setObjectName("pageSubtitle");
    headingLayout->addWidget(titleLabel);
    headingLayout->addWidget(subtitleLabel);
    headerLayout->addLayout(headingLayout);
    headerLayout->addStretch();

    QLabel *userLabel = new QLabel(
        "Logged in as: " +
        QString::fromStdString(currentUser.getUsername()) +
        " (" +
        QString::fromStdString(currentUser.getRoleName()) + ")",
        headerFrame);
    userLabel->setObjectName("userBadge");
    headerLayout->addWidget(userLabel);

    QPushButton *logoutButton = new QPushButton("Log out", headerFrame);
    logoutButton->setObjectName("logoutButton");
    headerLayout->addWidget(logoutButton);
    pageLayout->addWidget(headerFrame);

    QScrollArea *scrollArea = new QScrollArea(centralWidget);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    QWidget *contentWidget = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(contentWidget);
    mainLayout->setContentsMargins(0, 16, 14, 26);
    mainLayout->setSpacing(28);

    // Student details
    QGroupBox *studentGroup = new QGroupBox("Student Details", contentWidget);
    QGridLayout *studentLayout = new QGridLayout(studentGroup);
    studentLayout->setContentsMargins(18, 24, 18, 18);
    studentLayout->setHorizontalSpacing(28);
    studentLayout->setVerticalSpacing(24);
    studentLayout->setColumnStretch(0, 1);
    studentLayout->setColumnStretch(1, 1);

    studentIdInput = new QLineEdit(studentGroup);
    fullnameInput = new QLineEdit(studentGroup);
    programInput = new QLineEdit(studentGroup);
    sectionInput = new QLineEdit(studentGroup);
    studentIdInput->setPlaceholderText("Enter student ID");
    fullnameInput->setPlaceholderText("Enter full name");
    programInput->setPlaceholderText("Enter program");
    sectionInput->setPlaceholderText("Enter section");

    auto addFormField = [](QGridLayout *layout,
                           const QString &labelText,
                           QLineEdit *input,
                           int row,
                           int column) {
        QVBoxLayout *fieldLayout = new QVBoxLayout;
        fieldLayout->setContentsMargins(0, 0, 0, 0);
        fieldLayout->setSpacing(8);
        fieldLayout->addWidget(new QLabel(labelText, input->parentWidget()));
        fieldLayout->addWidget(input);
        layout->addLayout(fieldLayout, row, column);
    };

    addFormField(studentLayout, "Student ID:", studentIdInput, 0, 0);
    addFormField(studentLayout, "Full Name:", fullnameInput, 0, 1);
    addFormField(studentLayout, "Program:", programInput, 1, 0);
    addFormField(studentLayout, "Section:", sectionInput, 1, 1);

    mainLayout->addWidget(studentGroup);

    // Subject details
    QGroupBox *subjectGroup = new QGroupBox("Subject Details", contentWidget);
    QGridLayout *subjectLayout = new QGridLayout(subjectGroup);
    subjectLayout->setContentsMargins(18, 24, 18, 18);
    subjectLayout->setHorizontalSpacing(28);
    subjectLayout->setVerticalSpacing(24);
    subjectLayout->setColumnStretch(0, 1);
    subjectLayout->setColumnStretch(1, 1);

    subjectNameInput = new QLineEdit(subjectGroup);
    subjectCodeInput = new QLineEdit(subjectGroup);
    unitsInput = new QLineEdit(subjectGroup);
    gradeInput = new QLineEdit(subjectGroup);
    subjectNameInput->setPlaceholderText("Subject name");
    subjectCodeInput->setPlaceholderText("Subject code");
    unitsInput->setPlaceholderText("Units");
    gradeInput->setPlaceholderText("Grade");

    addFormField(subjectLayout, "Subject Name:", subjectNameInput, 0, 0);
    addFormField(subjectLayout, "Subject Code:", subjectCodeInput, 0, 1);
    addFormField(subjectLayout, "Units:", unitsInput, 1, 0);
    addFormField(subjectLayout, "Grade:", gradeInput, 1, 1);

    mainLayout->addWidget(subjectGroup);

    // Buttons
    QGroupBox *actionsGroup = new QGroupBox("Actions", contentWidget);
    QGridLayout *buttonLayout = new QGridLayout;
    buttonLayout->setContentsMargins(18, 24, 18, 18);
    buttonLayout->setHorizontalSpacing(22);
    buttonLayout->setVerticalSpacing(20);
    actionsGroup->setLayout(buttonLayout);

    QPushButton *viewInfoButton = new QPushButton("View Information", this);
    QPushButton *viewGradesButton = new QPushButton("View Grades", this);
    QPushButton *computeGwaButton = new QPushButton("Compute GWA", this);
    QPushButton *findButton = new QPushButton("Find Student", this);
    QPushButton *requestDocumentButton = new QPushButton("Request Document", this);
    QPushButton *myRequestsButton = new QPushButton("My Requests", this);
    QPushButton *reviewRequestsButton = new QPushButton("Review Requests", this);
    QPushButton *createAccountButton = new QPushButton("Create Account", this);
    QPushButton *printButton = new QPushButton("Generate Report Card", this);

    QPushButton *addStudentButton = new QPushButton("Add Student", this);
    QPushButton *enrollButton = new QPushButton("Enroll Student", this);
    QPushButton *addSubjectButton = new QPushButton("Add Subject", this);
    QPushButton *updateGradeButton = new QPushButton("Update Grade", this);

    QPushButton *updateInfoButton = new QPushButton("Update Info", this);
    QPushButton *saveButton = new QPushButton("Save Records", this);
    QPushButton *loadButton = new QPushButton("Load Records", this);
    findButton->setProperty("primary", true);
    enrollButton->setProperty("primary", true);

    const bool canEditRecords =
        currentUser.canAddStudent() ||
        currentUser.canAddSubject() ||
        currentUser.canUpdateGrade() ||
        currentUser.canUpdateStudentInfo();
    const bool isTeacher = currentUser.getRole() == Role::TEACHER;
    const bool isSchoolAdmin = currentUser.getRole() == Role::SCHOOL_ADMIN;
    const bool isStudent = currentUser.getRole() == Role::STUDENT;

    subjectGroup->setVisible(canEditRecords);

    if (isStudent) {
        buttonLayout->addWidget(viewInfoButton, 0, 0);
        buttonLayout->addWidget(viewGradesButton, 0, 1);
        buttonLayout->addWidget(computeGwaButton, 0, 2);
        buttonLayout->addWidget(requestDocumentButton, 1, 0);
        buttonLayout->addWidget(myRequestsButton, 1, 1);
    } else {
        std::vector<QPushButton*> actions;
        actions.push_back(findButton);
        actions.push_back(viewInfoButton);
        actions.push_back(viewGradesButton);
        actions.push_back(computeGwaButton);
        actions.push_back(addStudentButton);

        if (isSchoolAdmin) {
            actions.push_back(enrollButton);
            actions.push_back(updateInfoButton);
        }

        actions.push_back(addSubjectButton);
        actions.push_back(updateGradeButton);
        actions.push_back(saveButton);
        actions.push_back(loadButton);

        if (isSchoolAdmin) {
            actions.push_back(reviewRequestsButton);
            actions.push_back(createAccountButton);
        }

        actions.push_back(printButton);

        for (std::size_t index = 0; index < actions.size(); ++index) {
            buttonLayout->addWidget(
                actions[index],
                static_cast<int>(index / 4),
                static_cast<int>(index % 4));
        }
    }

    mainLayout->addWidget(actionsGroup);

    QGroupBox *resultsGroup = new QGroupBox("Results", contentWidget);
    QVBoxLayout *resultsLayout = new QVBoxLayout(resultsGroup);
    resultsLayout->setContentsMargins(18, 24, 18, 18);
    outputArea = new QTextEdit(resultsGroup);
    outputArea->setReadOnly(true);
    outputArea->setMinimumHeight(150);
    outputArea->setPlaceholderText(
        "Find a student or choose an action to view information.");
    resultsLayout->addWidget(outputArea);
    mainLayout->addWidget(resultsGroup);

    scrollArea->setWidget(contentWidget);
    pageLayout->addWidget(scrollArea, 1);
    setCentralWidget(centralWidget);

    connect(logoutButton, &QPushButton::clicked,
            this, &QWidget::close);
    connect(findButton, &QPushButton::clicked,
            this, &MainWindow::findStudent);
    connect(viewInfoButton, &QPushButton::clicked,
            this, &MainWindow::viewInfo);

    connect(viewGradesButton, &QPushButton::clicked,
            this, &MainWindow::viewGrades);
    connect(requestDocumentButton, &QPushButton::clicked,
            this, &MainWindow::requestDocument);
    connect(myRequestsButton, &QPushButton::clicked,
            this, &MainWindow::viewMyDocumentRequests);
    connect(reviewRequestsButton, &QPushButton::clicked,
            this, &MainWindow::reviewDocumentRequests);
    connect(createAccountButton, &QPushButton::clicked,
            this, &MainWindow::createAccount);
    connect(printButton, &QPushButton::clicked,
            this, &MainWindow::generateReportCard);

    connect(computeGwaButton, &QPushButton::clicked,
            this, &MainWindow::computeGwa);

    connect(addStudentButton, &QPushButton::clicked,
            this, &MainWindow::addStudent);
    connect(enrollButton, &QPushButton::clicked,
            this, &MainWindow::enrollStudent);

    connect(addSubjectButton, &QPushButton::clicked,
            this, &MainWindow::addSubject);

    connect(updateGradeButton, &QPushButton::clicked,
            this, &MainWindow::updateGrade);

    connect(updateInfoButton, &QPushButton::clicked,
            this, &MainWindow::updateStudentInfo);

    connect(saveButton, &QPushButton::clicked,
            this, &MainWindow::saveRecords);

    connect(loadButton, &QPushButton::clicked,
            this, &MainWindow::loadRecords);

    findButton->setVisible(currentUser.canViewAllStudents());
    addStudentButton->setVisible(isTeacher || isSchoolAdmin);
    enrollButton->setVisible(isSchoolAdmin);
    requestDocumentButton->setVisible(isStudent);
    myRequestsButton->setVisible(isStudent);
    reviewRequestsButton->setVisible(isSchoolAdmin);
    createAccountButton->setVisible(isSchoolAdmin);
    printButton->setVisible(isTeacher || isSchoolAdmin);
    studentGroup->setVisible(!isStudent);

    if (!currentUser.canViewOwnInfo() &&
        !currentUser.canViewAllStudents()) {
        viewInfoButton->setEnabled(false);
        viewGradesButton->setEnabled(false);
        computeGwaButton->setEnabled(false);
    }

    if (!currentUser.canAddStudent()) {
        addStudentButton->setEnabled(false);
    }

    if (!currentUser.canAddSubject()) {
        addSubjectButton->setEnabled(false);
    }

    if (!currentUser.canUpdateGrade()) {
        updateGradeButton->setEnabled(false);
    }

    if (!currentUser.canUpdateStudentInfo()) {
        updateInfoButton->setEnabled(false);
    }

    if (!currentUser.canSaveOrLoadFiles()) {
        saveButton->setEnabled(false);
        loadButton->setEnabled(false);
    }

    if (isStudent) {
        studentIdInput->setText(QString::number(currentUser.getLinkedStudentId()));
        addStudentButton->setVisible(false);
        enrollButton->setVisible(false);
        findButton->setVisible(false);
        addSubjectButton->setVisible(false);
        updateGradeButton->setVisible(false);
        updateInfoButton->setVisible(false);
        saveButton->setVisible(false);
        loadButton->setVisible(false);
    }

    if (isStudent) {
        studentIdInput->setReadOnly(true);
        fullnameInput->setReadOnly(true);
        programInput->setReadOnly(true);
        sectionInput->setReadOnly(true);
        subjectNameInput->setReadOnly(true);
        subjectCodeInput->setReadOnly(true);
        unitsInput->setReadOnly(true);
        gradeInput->setReadOnly(true);
    }
}

void MainWindow::closeEvent(QCloseEvent *event) {
    emit logoutRequested();
    event->accept();
}

bool MainWindow::loadSelectedStudent(Student& student) {
    int studentId = currentUser.getLinkedStudentId();
    if (currentUser.canViewAllStudents()) {
        bool ok = false;
        studentId = studentIdInput->text().toInt(&ok);
        if (!ok) {
            QMessageBox::warning(
                this, "Invalid ID", "Please enter a valid Student ID.");
            return false;
        }
    }

    QString error;
    if (!recordManager.findStudentInDatabase(studentId, student, error)) {
        QMessageBox::warning(this, "Student Lookup", error);
        return false;
    }
    return true;
}

void MainWindow::findStudent() {
    Student student;
    if (!loadSelectedStudent(student)) {
        return;
    }

    studentIdInput->setText(QString::number(student.getStudentId()));
    fullnameInput->setText(QString::fromStdString(student.getFullname()));
    programInput->setText(QString::fromStdString(student.getProgram()));
    sectionInput->setText(QString::number(student.getSection()));
    outputArea->setPlainText(QString::fromStdString(student.getInfoText()));
}

void MainWindow::viewInfo() {
    Student student;
    if (!loadSelectedStudent(student)) {
        return;
    }

    outputArea->setPlainText(
        QString::fromStdString(student.getInfoText()));
}

void MainWindow::viewGrades() {
    Student student;
    if (!loadSelectedStudent(student)) {
        return;
    }

    outputArea->setPlainText(
        QString::fromStdString(
            student.getGrade().getGradesText()));
}

void MainWindow::requestDocument() {
    if (currentUser.getRole() != Role::STUDENT) {
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Request a Document");
    dialog.setMinimumWidth(440);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *description = new QLabel(
        "Choose a document. Your request will be sent to the school office "
        "for review.", &dialog);
    description->setWordWrap(true);
    layout->addWidget(description);

    QFormLayout *form = new QFormLayout;
    QComboBox *documentType = new QComboBox(&dialog);
    documentType->addItems({
        "Certificate of Enrollment",
        "Transcript of Records",
        "Good Moral Certificate",
        "Form 137",
        "Form 138"
    });
    form->addRow("Document type:", documentType);
    layout->addLayout(form);

    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText("Submit Request");
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    QString error;
    if (!recordManager.createDocumentRequest(
            currentUser.getLinkedStudentId(),
            documentType->currentText(),
            error)) {
        QMessageBox::critical(
            this, "Request Failed", "Could not submit the request:\n" + error);
        return;
    }

    QMessageBox::information(
        this,
        "Request Submitted",
        "Your document request is pending school-admin review.");
}

void MainWindow::viewMyDocumentRequests() {
    if (currentUser.getRole() != Role::STUDENT) {
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("My Document Requests");
    dialog.resize(1050, 440);
    QVBoxLayout layout(&dialog);
    QTableWidget table(&dialog);
    table.setColumnCount(5);
    table.setHorizontalHeaderLabels({
        "Document", "Status", "Requested", "Scheduled pickup", "Request ID"
    });
    table.setEditTriggers(QAbstractItemView::NoEditTriggers);
    table.setAlternatingRowColors(true);
    table.setWordWrap(false);
    table.setTextElideMode(Qt::ElideRight);
    QHeaderView *header = table.horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::Stretch);
    header->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(3, QHeaderView::Interactive);
    table.setColumnWidth(3, 240);
    layout.addWidget(&table);

    QLabel scheduleDetails(
        "Select a request to see its complete pickup schedule.", &dialog);
    scheduleDetails.setWordWrap(true);
    layout.addWidget(&scheduleDetails);

    QDialogButtonBox buttons(QDialogButtonBox::Close, &dialog);
    QPushButton *refreshButton = buttons.addButton(
        "Refresh", QDialogButtonBox::ActionRole);
    layout.addWidget(&buttons);
    connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::accept);

    auto refreshRequests = [this, &table, &scheduleDetails]() {
        std::vector<DocumentRequest> currentRequests;
        QString refreshError;
        if (!recordManager.getStudentDocumentRequests(
                currentUser.getLinkedStudentId(), currentRequests,
                refreshError)) {
            QMessageBox::critical(
                this, "Request History Error",
                "Could not refresh your document requests:\n" + refreshError);
            return;
        }

        table.setRowCount(static_cast<int>(currentRequests.size()));
        for (std::size_t row = 0; row < currentRequests.size(); ++row) {
            const DocumentRequest& request = currentRequests[row];
            table.setItem(
                static_cast<int>(row), 0,
                new QTableWidgetItem(
                    QString::fromStdString(request.documentType)));
            table.setItem(
                static_cast<int>(row), 1,
                new QTableWidgetItem(QString::fromStdString(request.status)));
            table.setItem(
                static_cast<int>(row), 2,
                new QTableWidgetItem(
                    QString::fromStdString(request.requestedAt)));
            const QString rawScheduledAt =
                QString::fromStdString(request.scheduledAt);
            const QDateTime parsedScheduledAt =
                QDateTime::fromString(rawScheduledAt, Qt::ISODate);
            const QString scheduledText = parsedScheduledAt.isValid()
                ? parsedScheduledAt.toString("yyyy-MM-dd hh:mm AP")
                : (rawScheduledAt.isEmpty()
                       ? "Not scheduled"
                       : rawScheduledAt);
            QTableWidgetItem *scheduledItem =
                new QTableWidgetItem(scheduledText);
            scheduledItem->setToolTip(scheduledText);
            table.setItem(static_cast<int>(row), 3, scheduledItem);
            table.setItem(
                static_cast<int>(row), 4,
                new QTableWidgetItem(QString::number(request.id)));
        }
        scheduleDetails.setText(
            "Select a request to see its complete pickup schedule.");
    };

    connect(refreshButton, &QPushButton::clicked, &dialog, refreshRequests);
    connect(&table, &QTableWidget::currentCellChanged, &dialog,
            [&table, &scheduleDetails](int currentRow, int, int, int) {
                if (currentRow < 0 || !table.item(currentRow, 3)) {
                    scheduleDetails.setText(
                        "Select a request to see its complete pickup schedule.");
                    return;
                }
                scheduleDetails.setText(
                    "Scheduled pickup: " + table.item(currentRow, 3)->text());
            });

    refreshRequests();
    dialog.exec();
}

void MainWindow::reviewDocumentRequests() {
    if (currentUser.getRole() != Role::SCHOOL_ADMIN) {
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Document Requests");
    dialog.resize(900, 500);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *description = new QLabel(
        "Review student document requests. Only pending requests can be updated.",
        &dialog);
    description->setWordWrap(true);
    layout->addWidget(description);

    QTableWidget *table = new QTableWidget(&dialog);
    table->setColumnCount(7);
    table->setHorizontalHeaderLabels({
        "Request ID", "Student ID", "Student", "Document", "Status",
        "Requested", "Scheduled pickup"
    });
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    layout->addWidget(table);

    QHBoxLayout *actions = new QHBoxLayout;
    QPushButton *refreshButton = new QPushButton("Refresh", &dialog);
    QPushButton *approveButton = new QPushButton("Accept Selected", &dialog);
    QPushButton *rejectButton = new QPushButton("Reject Selected", &dialog);
    QPushButton *closeButton = new QPushButton("Close", &dialog);
    approveButton->setProperty("primary", true);
    actions->addWidget(refreshButton);
    actions->addStretch();
    actions->addWidget(approveButton);
    actions->addWidget(rejectButton);
    actions->addWidget(closeButton);
    layout->addLayout(actions);

    auto refreshRequests = [this, table]() {
        std::vector<DocumentRequest> requests;
        QString error;
        if (!recordManager.getDocumentRequests(requests, error)) {
            QMessageBox::critical(
                this,
                "Request List Error",
                "Could not load document requests:\n" + error);
            return;
        }

        table->setRowCount(static_cast<int>(requests.size()));
        for (std::size_t row = 0; row < requests.size(); ++row) {
            const DocumentRequest& request = requests[row];
            table->setItem(
                static_cast<int>(row), 0,
                new QTableWidgetItem(QString::number(request.id)));
            table->setItem(
                static_cast<int>(row), 1,
                new QTableWidgetItem(QString::number(request.studentId)));
            table->setItem(
                static_cast<int>(row), 2,
                new QTableWidgetItem(QString::fromStdString(request.studentName)));
            table->setItem(
                static_cast<int>(row), 3,
                new QTableWidgetItem(QString::fromStdString(request.documentType)));
            table->setItem(
                static_cast<int>(row), 4,
                new QTableWidgetItem(QString::fromStdString(request.status)));
            table->setItem(
                static_cast<int>(row), 5,
                new QTableWidgetItem(QString::fromStdString(request.requestedAt)));
            table->setItem(
                static_cast<int>(row), 6,
                new QTableWidgetItem(QString::fromStdString(request.scheduledAt)));
        }
    };

    auto updateSelectedRequest = [this, table, &refreshRequests](
                                     const QString& status,
                                     const QDateTime& scheduledAt) {
        const int row = table->currentRow();
        if (row < 0 || !table->item(row, 0)) {
            QMessageBox::warning(
                this, "Select a Request", "Select a request row first.");
            return;
        }

        const int requestId = table->item(row, 0)->text().toInt();
        QString error;
        if (!recordManager.updateDocumentRequestStatus(
                requestId, status, scheduledAt, error)) {
            QMessageBox::warning(this, "Update Failed", error);
            return;
        }

        refreshRequests();
    };

    connect(refreshButton, &QPushButton::clicked,
            &dialog, refreshRequests);
    connect(approveButton, &QPushButton::clicked, &dialog,
            [this, &dialog, updateSelectedRequest]() {
                QDialog scheduleDialog(&dialog);
                scheduleDialog.setWindowTitle("Schedule Document Pickup");
                QFormLayout form(&scheduleDialog);
                QDateTimeEdit scheduledAt(&scheduleDialog);
                scheduledAt.setCalendarPopup(true);
                scheduledAt.setDisplayFormat("yyyy-MM-dd hh:mm AP");
                scheduledAt.setMinimumDateTime(
                    QDateTime::currentDateTime().addSecs(60));
                scheduledAt.setDateTime(
                    QDateTime::currentDateTime().addDays(1));
                form.addRow("Pickup date and time:", &scheduledAt);
                QDialogButtonBox buttons(
                    QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                    &scheduleDialog);
                buttons.button(QDialogButtonBox::Ok)->setText("Accept Request");
                form.addRow(&buttons);
                connect(&buttons, &QDialogButtonBox::accepted,
                        &scheduleDialog, &QDialog::accept);
                connect(&buttons, &QDialogButtonBox::rejected,
                        &scheduleDialog, &QDialog::reject);
                if (scheduleDialog.exec() == QDialog::Accepted) {
                    updateSelectedRequest("Accepted", scheduledAt.dateTime());
                }
            });
    connect(rejectButton, &QPushButton::clicked, &dialog,
            [updateSelectedRequest]() {
                updateSelectedRequest("Rejected", QDateTime());
            });
    connect(closeButton, &QPushButton::clicked,
            &dialog, &QDialog::accept);

    refreshRequests();
    dialog.exec();
}

void MainWindow::createAccount() {
    if (currentUser.getRole() != Role::SCHOOL_ADMIN) {
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Create Account");
    QFormLayout form(&dialog);

    QLineEdit username(&dialog);
    QLineEdit password(&dialog);
    password.setEchoMode(QLineEdit::Password);
    QComboBox role(&dialog);
    role.addItem("Student", static_cast<int>(Role::STUDENT));
    role.addItem("Teacher", static_cast<int>(Role::TEACHER));
    role.addItem("School Admin", static_cast<int>(Role::SCHOOL_ADMIN));
    QLineEdit studentId(&dialog);
    studentId.setPlaceholderText("Existing student ID");

    form.addRow("Username:", &username);
    form.addRow("Password:", &password);
    form.addRow("Role:", &role);
    form.addRow("Student ID:", &studentId);
    const bool isStudentRole = role.currentData().toInt() ==
        static_cast<int>(Role::STUDENT);
    studentId.setVisible(isStudentRole);
    form.labelForField(&studentId)->setVisible(isStudentRole);
    connect(&role, qOverload<int>(&QComboBox::currentIndexChanged),
            &dialog, [&role, &studentId, &form](int) {
                const bool isStudent = role.currentData().toInt() ==
                    static_cast<int>(Role::STUDENT);
                studentId.setVisible(isStudent);
                form.labelForField(&studentId)->setVisible(isStudent);
            });

    QDialogButtonBox buttons(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons.button(QDialogButtonBox::Ok)->setText("Create Account");
    form.addRow(&buttons);
    connect(&buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    bool studentIdOk = true;
    const int linkedStudentId = role.currentData().toInt() ==
            static_cast<int>(Role::STUDENT)
        ? studentId.text().toInt(&studentIdOk)
        : 0;
    if (!studentIdOk) {
        QMessageBox::warning(this, "Invalid Student ID",
                             "Enter a valid student ID.");
        return;
    }

    QString error;
    if (!loginSystem.createAccount(
            username.text(),
            password.text(),
            static_cast<Role>(role.currentData().toInt()),
            linkedStudentId,
            error)) {
        QMessageBox::warning(this, "Account Creation Failed", error);
        return;
    }

    QMessageBox::information(this, "Account Created",
                             "The account was saved to the database.");
}

void MainWindow::printRecords() {
    if (!currentUser.canViewAllStudents()) {
        return;
    }
    const QString text = outputArea->toPlainText();
    if (text.trimmed().isEmpty()) {
        QMessageBox::information(
            this, "Nothing to Print", "View a student's information or grades first.");
        return;
    }

    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog dialog(&printer, this);
    dialog.setWindowTitle("Print Student Record");
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    QTextDocument document;
    document.setPlainText(text);
    document.print(&printer);
}

void MainWindow::generateReportCard() {
    if (!currentUser.canViewAllStudents()) {
        return;
    }

    Student student;
    if (!loadSelectedStudent(student)) {
        return;
    }

    const QString studentId =
        QString::number(student.getStudentId()).toHtmlEscaped();
    const QString fullname =
        QString::fromStdString(student.getFullname()).toHtmlEscaped();
    const QString program =
        QString::fromStdString(student.getProgram()).toHtmlEscaped();
    const QString section =
        QString::number(student.getSection()).toHtmlEscaped();
    const QString generatedBy =
        QString::fromStdString(currentUser.getUsername()).toHtmlEscaped();
    const QString roleName =
        QString::fromStdString(currentUser.getRoleName()).toHtmlEscaped();
    const QString date =
        QDate::currentDate().toString("MMMM d, yyyy").toHtmlEscaped();

    QString report;
    report += "<div style='font-family:Segoe UI,Arial,sans-serif;'>";
    report += "<h1 style='text-align:center;margin-bottom:4px;'>REPORT CARD</h1>";
    report += "<p style='text-align:center;color:#475569;'>Student Academic Record</p>";
    report += "<hr>";
    report += "<table width='100%' style='margin:16px 0;'>"
              "<tr><td><b>Student ID:</b> " + studentId + "</td>"
              "<td><b>Section:</b> " + section + "</td></tr>"
              "<tr><td><b>Full Name:</b> " + fullname + "</td>"
              "<td><b>Program:</b> " + program + "</td></tr>"
              "</table>";

    report += "<table width='100%' border='1' cellspacing='0' cellpadding='8'"
              " style='border-collapse:collapse;'>"
              "<thead><tr style='background:#e2e8f0;'>"
              "<th>Subject Code</th><th>Subject Name</th><th>Units</th>"
              "<th>Grade</th><th>Remarks</th></tr></thead><tbody>";

    const Grade& gradeRecord = student.getGrade();
    if (gradeRecord.isEmpty()) {
        report += "<tr><td colspan='5' style='text-align:center;'>"
                  "No grades recorded</td></tr>";
    } else {
        for (const Subject& subject : gradeRecord.getSubjects()) {
            report += "<tr>";
            report += "<td>" +
                QString::fromStdString(subject.subjCode).toHtmlEscaped() + "</td>";
            report += "<td>" +
                QString::fromStdString(subject.subjName).toHtmlEscaped() + "</td>";
            report += "<td style='text-align:center;'>" +
                QString::number(subject.units) + "</td>";
            report += "<td style='text-align:center;'>" +
                QString::number(subject.grade, 'f', 2) + "</td>";
            report += "<td>" +
                QString::fromStdString(subject.remarks).toHtmlEscaped() + "</td>";
            report += "</tr>";
        }
    }
    report += "</tbody></table>";

    const float gwa = gradeRecord.computeGwa();
    report += "<p style='font-size:14pt;margin-top:18px;'>"
              "<b>Overall GWA:</b> " +
              QString::number(gwa, 'f', 2) + "</p>";
    report += "<hr>";
    report += "<table width='100%' style='margin-top:24px;'>"
              "<tr><td>Generated by: " + generatedBy +
              " (" + roleName + ")</td>"
              "<td style='text-align:right;'>Date: " + date + "</td></tr>"
              "</table>";
    report += "</div>";

    outputArea->setHtml(report);

    QPrinter printer(QPrinter::HighResolution);
    printer.setPageOrientation(QPageLayout::Portrait);
    QPrintDialog dialog(&printer, this);
    dialog.setWindowTitle("Generate and Print Report Card");
    if (dialog.exec() == QDialog::Accepted) {
        QTextDocument document;
        document.setHtml(report);
        document.print(&printer);
        QMessageBox::information(
            this,
            "Report Card Generated",
            "The report card was generated for " +
                QString::fromStdString(student.getFullname()) + ".");
    }
}

void MainWindow::computeGwa() {
    int studentId = currentUser.getLinkedStudentId();

    if (currentUser.canViewAllStudents()) {
        bool ok = false;
        studentId = studentIdInput->text().toInt(&ok);

        if (!ok) {
            QMessageBox::warning(this, "Invalid ID",
                                 "Please enter a valid Student ID.");
            return;
        }
    }

    if (recordManager.computeGwa(studentId)) {
        if (currentUser.canSaveOrLoadFiles() && !persistChanges()) {
            return;
        }

        outputArea->setPlainText(
            QString::fromStdString(
                recordManager.getStudentInfo(studentId)));
    } else {
        QMessageBox::warning(this, "Error",
                             "Unable to compute GWA.");
    }
}

void MainWindow::addStudent() {
    if (!currentUser.canAddStudent()) {
        return;
    }

    bool idOk = false;
    bool sectionOk = false;

    int studentId = studentIdInput->text().toInt(&idOk);
    int section = sectionInput->text().toInt(&sectionOk);

    std::string fullname = fullnameInput->text().toStdString();
    std::string program = programInput->text().toStdString();

    if (!idOk || !sectionOk || fullname.empty() || program.empty()) {
        QMessageBox::warning(this, "Missing Information",
                             "Please complete all student details.");
        return;
    }

    if (recordManager.addStudent(studentId, fullname, program, section)) {
        if (!persistChanges()) {
            return;
        }

        QMessageBox::information(this, "Success",
                                 "Student added successfully.");
    } else {
        QMessageBox::warning(this, "Error",
                             "A student with this ID already exists.");
    }
}

void MainWindow::enrollStudent() {
    if (currentUser.getRole() != Role::SCHOOL_ADMIN) {
        return;
    }

    bool idOk = false;
    bool sectionOk = false;
    const int studentId = studentIdInput->text().toInt(&idOk);
    const int section = sectionInput->text().toInt(&sectionOk);
    const std::string fullname = fullnameInput->text().trimmed().toStdString();
    const std::string program = programInput->text().trimmed().toStdString();

    if (!idOk || studentId <= 0 || !sectionOk || section <= 0 ||
        fullname.empty() || program.empty()) {
        QMessageBox::warning(
            this,
            "Enrollment Details Required",
            "Enter a positive student ID and section, plus the student's "
            "full name and program.");
        return;
    }

    QString error;
    if (!recordManager.enrollStudent(
            studentId, fullname, program, section, error)) {
        QMessageBox::warning(this, "Enrollment Failed", error);
        return;
    }

    if (!recordManager.saveAllToFile()) {
        QMessageBox::warning(
            this,
            "Backup Not Updated",
            "The student is enrolled in the database, but the text-file "
            "backup could not be updated.");
    }

    QMessageBox::information(
        this,
        "Enrollment Complete",
        "The student profile was enrolled. No login account was created.");
    outputArea->setPlainText(
        QString::fromStdString(recordManager.getStudentInfo(studentId)));
}

void MainWindow::addSubject() {
    if (!currentUser.canAddSubject()) {
        return;
    }

    bool idOk = false;
    bool unitsOk = false;
    bool gradeOk = false;

    int studentId = studentIdInput->text().toInt(&idOk);
    int units = unitsInput->text().toInt(&unitsOk);
    float grade = gradeInput->text().toFloat(&gradeOk);

    Subject subject;
    subject.subjName = subjectNameInput->text().toStdString();
    subject.subjCode = subjectCodeInput->text().toStdString();
    subject.units = units;
    subject.grade = grade;

    if (!idOk || !unitsOk || !gradeOk ||
        subject.subjName.empty() || subject.subjCode.empty()) {
        QMessageBox::warning(this, "Missing Information",
                             "Please complete all subject details.");
        return;
    }

    if (recordManager.addSubject(studentId, subject)) {
        if (!persistChanges()) {
            return;
        }

        QMessageBox::information(this, "Success",
                                 "Subject added successfully.");
    } else {
        QMessageBox::warning(this, "Error",
                             "Unable to add subject. "
                             "Check the Student ID or subject code.");
    }
}

void MainWindow::updateGrade() {
    if (!currentUser.canUpdateGrade()) {
        return;
    }

    bool idOk = false;
    bool gradeOk = false;

    int studentId = studentIdInput->text().toInt(&idOk);
    float newGrade = gradeInput->text().toFloat(&gradeOk);

    std::string subjectCode = subjectCodeInput->text().toStdString();

    if (!idOk || !gradeOk || subjectCode.empty()) {
        QMessageBox::warning(this, "Missing Information",
                             "Please enter Student ID, Subject Code, and Grade.");
        return;
    }

    if (recordManager.updateGrade(studentId, subjectCode, newGrade)) {
        if (!persistChanges()) {
            return;
        }

        QMessageBox::information(this, "Success",
                                 "Grade updated successfully.");
    } else {
        QMessageBox::warning(this, "Error",
                             "Student or subject code not found.");
    }
}

void MainWindow::updateStudentInfo() {
    if (!currentUser.canUpdateStudentInfo()) {
        return;
    }

    bool idOk = false;
    bool sectionOk = false;

    int studentId = studentIdInput->text().toInt(&idOk);
    int section = sectionInput->text().toInt(&sectionOk);

    std::string fullname = fullnameInput->text().toStdString();
    std::string program = programInput->text().toStdString();

    if (!idOk || !sectionOk || fullname.empty() || program.empty()) {
        QMessageBox::warning(this, "Missing Information",
                             "Please complete all student details.");
        return;
    }

    if (recordManager.updateStudentInfo(
            studentId, fullname, program, section)) {
        if (!persistChanges()) {
            return;
        }

        QMessageBox::information(this, "Success",
                                 "Student information updated.");
    } else {
        QMessageBox::warning(this, "Error",
                             "Student not found.");
    }
}

void MainWindow::saveRecords() {
    if (!currentUser.canSaveOrLoadFiles()) {
        return;
    }

    if (!persistChanges()) {
        return;
    }
    QMessageBox::information(
        this, "Success", "Records were saved to the database.");
}

bool MainWindow::persistChanges() {
    QString databaseError;
    if (!recordManager.saveAllToDatabase(databaseError)) {
        QMessageBox::critical(
            this,
            "Database Save Failed",
            "The database could not save the changes:\n" + databaseError);
        return false;
    }

    if (!recordManager.saveAllToFile()) {
        QMessageBox::warning(
            this,
            "Backup Not Updated",
            "The database saved the changes, but the text-file backup "
            "could not be updated.");
    }
    return true;
}

void MainWindow::loadRecords() {
    if (!currentUser.canSaveOrLoadFiles()) {
        return;
    }

    if (recordManager.loadFromFile()) {
        QString databaseError;
        if (!recordManager.saveAllToDatabase(databaseError)) {
            QMessageBox::critical(
                this,
                "Database Save Failed",
                "The loaded records could not be copied to the database:\n" +
                    databaseError);
            return;
        }
        QMessageBox::information(this, "Success",
                                 "Records loaded successfully.");
    } else {
        QMessageBox::warning(this, "Error",
                             "Unable to load records.");
    }
}