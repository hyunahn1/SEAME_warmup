#include "RacingGame.h"
#include <QPainter>
#include <QHBoxLayout>
#include <QDebug>
#include <QMessageBox>
#include <QRandomGenerator>

// ========== CarWidget 구현 ==========
CarWidget::CarWidget(Car *car, int laneY, QWidget *parent)
    : QWidget(parent)
    , m_car(car)
    , m_laneY(laneY)
    , m_position(0)
{
    setFixedSize(900, 80);
}

void CarWidget::updatePosition(int position)
{
    m_position = position;
    update();  // 다시 그리기
}

void CarWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 레인 배경
    painter.fillRect(0, 0, width(), height(), QColor(240, 240, 240));
    
    // 레인 경계선
    painter.setPen(QPen(Qt::gray, 2, Qt::DashLine));
    painter.drawLine(0, height(), width(), height());
    
    // 자동차 그리기 (간단한 사각형)
    painter.setBrush(m_car->color());
    painter.setPen(Qt::black);
    
    int carWidth = 60;
    int carHeight = 30;
    int carX = m_position;
    int carY = (height() - carHeight) / 2;
    
    // 자동차 본체
    painter.drawRoundedRect(carX, carY, carWidth, carHeight, 5, 5);
    
    // 자동차 이름
    painter.setPen(Qt::white);
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    painter.drawText(carX, carY, carWidth, carHeight, 
                     Qt::AlignCenter, m_car->name());
}

// ========== RacingGame 구현 ==========
RacingGame::RacingGame(QWidget *parent)
    : QMainWindow(parent)
    , m_track(nullptr)
    , m_raceRunning(false)
    , m_finishedCount(0)
{
    setWindowTitle("Qt Multithreading Racing Game");
    setMinimumSize(1000, 600);
    
    m_track = new RaceTrack(this);
    m_uiUpdateTimer = new QTimer(this);
    
    setupUI();
    createCars();
    
    // UI update timer (60 FPS)
    connect(m_uiUpdateTimer, &QTimer::timeout, this, &RacingGame::updateUI);
    
    qDebug() << "RacingGame initialized";
}

RacingGame::~RacingGame()
{
    cleanupThreads();
}

void RacingGame::setupUI()
{
    // 중앙 위젯
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // Status label with dark background and white text
    m_statusLabel = new QLabel("Ready - Press Start to begin race", this);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_statusLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "    padding: 12px;"
        "    background-color: #212121;"  // Dark gray/black
        "    color: #ffffff;"              // White text
        "    border-bottom: 2px solid #424242;"
        "}"
    );
    mainLayout->addWidget(m_statusLabel);
    
    // Track widget container
    m_trackWidget = new QWidget(this);
    m_trackWidget->setMinimumHeight(400);
    m_trackWidget->setStyleSheet(
        "QWidget {"
        "    background-color: #e8f5e9;"
        "    border: 1px solid #c8e6c9;"
        "}"
    );
    mainLayout->addWidget(m_trackWidget);
    
    // Control buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    m_startButton = new QPushButton("Start Race", this);
    m_pauseButton = new QPushButton("Pause", this);
    m_resetButton = new QPushButton("Reset", this);
    
    QString buttonStyle = 
        "QPushButton {"
        "    font-size: 14px;"
        "    font-weight: 600;"
        "    padding: 12px 24px;"
        "    border: none;"
        "    border-radius: 4px;"
        "    color: white;"
        "}"
        "QPushButton:hover {"
        "    opacity: 0.9;"
        "}"
        "QPushButton:disabled {"
        "    background-color: #bdbdbd;"
        "    color: #757575;"
        "}";
    
    m_startButton->setStyleSheet(buttonStyle + "QPushButton { background-color: #4caf50; }");
    m_pauseButton->setStyleSheet(buttonStyle + "QPushButton { background-color: #ff9800; }");
    m_resetButton->setStyleSheet(buttonStyle + "QPushButton { background-color: #2196f3; }");
    
    m_pauseButton->setEnabled(false);
    
    buttonLayout->addWidget(m_startButton);
    buttonLayout->addWidget(m_pauseButton);
    buttonLayout->addWidget(m_resetButton);
    
    mainLayout->addLayout(buttonLayout);
    
    // 시그널 연결
    connect(m_startButton, &QPushButton::clicked, this, &RacingGame::onStartRace);
    connect(m_pauseButton, &QPushButton::clicked, this, &RacingGame::onPauseRace);
    connect(m_resetButton, &QPushButton::clicked, this, &RacingGame::onResetRace);
}

void RacingGame::createCars()
{
    // 5 cars with different colors
    QList<QPair<QString, QColor>> carData = {
        {"Red", Qt::red},
        {"Blue", Qt::blue},
        {"Green", Qt::darkGreen},
        {"Yellow", Qt::darkYellow},
        {"Purple", QColor(128, 0, 128)}
    };
    
    QVBoxLayout *trackLayout = new QVBoxLayout(m_trackWidget);
    trackLayout->setSpacing(0);
    trackLayout->setContentsMargins(0, 0, 0, 0);
    
    for (int i = 0; i < carData.size(); ++i) {
        // Create Car object
        Car *car = new Car(carData[i].first, carData[i].second, this);
        
        // Set random speed for each car (3-8 range for variety)
        int randomSpeed = QRandomGenerator::global()->bounded(3, 9);
        car->setSpeed(randomSpeed);
        qDebug() << car->name() << "initial speed:" << randomSpeed;
        
        m_cars.append(car);
        
        // Create CarWidget
        int laneY = i * 80;
        CarWidget *carWidget = new CarWidget(car, laneY, m_trackWidget);
        m_carWidgets.append(carWidget);
        trackLayout->addWidget(carWidget);
        
        // Connect Car's positionChanged signal to CarWidget update
        connect(car, &Car::positionChanged, 
                carWidget, &CarWidget::updatePosition);
    }
}

void RacingGame::onStartRace()
{
    if (m_raceRunning) {
        return;
    }
    
    qDebug() << "Race starting...";
    m_statusLabel->setText("Race in progress");
    m_raceRunning = true;
    m_finishedCount = 0;
    
    m_startButton->setEnabled(false);
    m_pauseButton->setEnabled(true);
    
    // Start UI update timer (60 FPS)
    m_uiUpdateTimer->start(16);
    
    // CRITICAL: Always cleanup old threads before creating new ones
    // This prevents moveToThread errors when restarting after reset
    if (!m_threads.isEmpty()) {
        cleanupThreads();
        // Wait a bit for cleanup to complete
        QThread::msleep(100);
    }
    
    // Randomize base speeds on a fresh start (after reset or first run)
    bool freshStart = true;
    for (Car *car : m_cars) {
        if (car->position() > 0) {
            freshStart = false;
            break;
        }
    }
    if (freshStart) {
        for (Car *car : m_cars) {
            int speed = QRandomGenerator::global()->bounded(3, 9); // 3..8
            car->setSpeed(speed);
        }
    }
    
    // Create fresh threads for each car
    for (Car *car : m_cars) {
        // Create new thread
        QThread *thread = new QThread(this);
        
        // Create NEW worker (never reuse workers!)
        CarWorker *worker = new CarWorker(car, m_track, &m_mutex);
        
        // Move worker to thread
        worker->moveToThread(thread);
        
        // Connect signals
        connect(thread, &QThread::started, worker, &CarWorker::run);
        connect(worker, &CarWorker::finished, thread, &QThread::quit);
        connect(worker, &CarWorker::carFinished, this, &RacingGame::onCarFinished);
        connect(worker, &CarWorker::finished, this, &RacingGame::onWorkerFinished);
        connect(thread, &QThread::finished, worker, &CarWorker::deleteLater);
        connect(thread, &QThread::finished, thread, &QThread::deleteLater);
        
        m_threads.append(thread);
        m_workers.append(worker);
        
        // Start thread
        thread->start();
    }
    
    qDebug() << "Started" << m_threads.size() << "worker threads";
}

void RacingGame::onPauseRace()
{
    if (!m_raceRunning) {
        return;
    }
    
    qDebug() << "Race paused";
    m_statusLabel->setText("Race paused");
    
    // Stop all workers
    for (const QPointer<CarWorker> &worker : m_workers) {
        if (worker) {
            worker->stop();
        }
    }
    
    m_raceRunning = false;
    m_pauseButton->setEnabled(false);
    m_startButton->setEnabled(true);
    m_uiUpdateTimer->stop();
}

void RacingGame::onResetRace()
{
    qDebug() << "Race reset";
    
    // Stop race if currently running
    if (m_raceRunning) {
        onPauseRace();
    }
    
    // CRITICAL: Clean up threads on reset to prevent crash on next Start
    cleanupThreads();
    QThread::msleep(100);  // Wait for cleanup to complete
    
    // Reset all cars to starting position
    for (Car *car : m_cars) {
        car->reset();
    }
    
    // Update all car widgets to starting position
    for (CarWidget *widget : m_carWidgets) {
        widget->updatePosition(0);
    }
    
    m_statusLabel->setText("Reset complete - Press Start to begin");
    m_startButton->setEnabled(true);
    m_pauseButton->setEnabled(false);
    m_finishedCount = 0;
}

void RacingGame::onCarPositionChanged(int position)
{
    Q_UNUSED(position);
    // CarWidget handles position updates automatically
}

void RacingGame::onCarFinished(const QString &carName)
{
    m_finishedCount++;
    
    qDebug() << carName << "finished - Position:" << m_finishedCount 
             << "of" << m_cars.size();
    
    QString message = QString("Position %1: %2").arg(m_finishedCount).arg(carName);
    m_statusLabel->setText(message);
    
    // Check if all cars have finished
    if (m_finishedCount >= m_cars.size()) {
        QTimer::singleShot(1000, this, [this]() {
            m_statusLabel->setText("Race complete - All cars finished");
            m_raceRunning = false;
            m_startButton->setEnabled(false);
            m_pauseButton->setEnabled(false);
            m_uiUpdateTimer->stop();
            
            QMessageBox::information(this, "Race Complete", 
                                   "All cars have crossed the finish line!");
        });
    }
}

void RacingGame::onWorkerFinished()
{
    qDebug() << "Worker thread finished";
}

void RacingGame::updateUI()
{
    // Periodic UI refresh
    update();
}

void RacingGame::cleanupThreads()
{
    // Stop all workers first
    for (const QPointer<CarWorker> &worker : m_workers) {
        if (worker) {
            worker->stop();
        }
    }
    
    // Ask all threads to stop
    for (const QPointer<QThread> &thread : m_threads) {
        if (thread) {
            thread->quit();
        }
    }
    
    // Wait for all threads to finish
    for (const QPointer<QThread> &thread : m_threads) {
        if (!thread) {
            continue;
        }
        if (!thread->wait(2000)) {
            qWarning() << "Thread did not finish within timeout";
            thread->terminate();
            thread->wait();
        }
    }
    
    // Safely delete workers in the main thread
    for (const QPointer<CarWorker> &worker : m_workers) {
        if (!worker) {
            continue;
        }
        worker->moveToThread(QThread::currentThread());
        worker->deleteLater();
    }
    
    for (const QPointer<QThread> &thread : m_threads) {
        if (thread) {
            thread->deleteLater();
        }
    }
    
    m_threads.clear();
    m_workers.clear();
}

void RacingGame::paintEvent(QPaintEvent *event)
{
    QMainWindow::paintEvent(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Draw finish line
    int finishX = m_track->finishLine();
    painter.setPen(QPen(QColor(211, 47, 47), 4));
    painter.drawLine(finishX, 50, finishX, height() - 100);
    
    // Draw finish line label
    painter.setPen(QColor(211, 47, 47));
    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.drawText(finishX - 30, 45, "FINISH");
}
