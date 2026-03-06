#ifndef RACINGGAME_H
#define RACINGGAME_H

#include <QMainWindow>
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QList>
#include <QThread>
#include <QPointer>
#include <QMutex>
#include <QVBoxLayout>
#include <QTimer>

#include "Car.h"
#include "RaceTrack.h"
#include "CarWorker.h"

/**
 * @class CarWidget
 * @brief Visual representation of a racing car
 * 
 * Custom widget that draws a car and updates its position in response
 * to signals from the Car object.
 */
class CarWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CarWidget(Car *car, int laneY, QWidget *parent = nullptr);
    
    /**
     * @brief Updates car position and triggers repaint
     * @param position New position value
     */
    void updatePosition(int position);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Car *m_car;
    int m_laneY;       // Lane Y position
    int m_position;    // Current X position
};

/**
 * @class RacingGame
 * @brief Main window for the multithreaded racing game
 * 
 * Manages multiple cars running in separate threads, handles UI updates,
 * and coordinates race state. All GUI updates occur in the main thread,
 * with worker threads communicating via signals and slots.
 */
class RacingGame : public QMainWindow
{
    Q_OBJECT

public:
    explicit RacingGame(QWidget *parent = nullptr);
    ~RacingGame();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onStartRace();
    void onPauseRace();
    void onResetRace();
    void onCarPositionChanged(int position);
    void onCarFinished(const QString &carName);
    void onWorkerFinished();
    void updateUI();

private:
    void setupUI();
    void createCars();
    void cleanupThreads();
    void drawTrack(QPainter &painter);
    void drawFinishLine(QPainter &painter);

    // UI Components
    QPushButton *m_startButton;
    QPushButton *m_pauseButton;
    QPushButton *m_resetButton;
    QLabel *m_statusLabel;
    QWidget *m_trackWidget;
    
    // Game Objects
    RaceTrack *m_track;
    QList<Car*> m_cars;
    QList<CarWidget*> m_carWidgets;
    
    // Multithreading
    QList<QPointer<QThread>> m_threads;
    QList<QPointer<CarWorker>> m_workers;
    QMutex m_mutex;  // Shared mutex for thread synchronization
    
    // State
    bool m_raceRunning;
    int m_finishedCount;
    QTimer *m_uiUpdateTimer;  // UI update timer
};

#endif // RACINGGAME_H
