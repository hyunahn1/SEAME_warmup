#include <QApplication>
#include "RacingGame.h"

/**
 * @file main.cpp
 * @brief Entry point for Qt Multithreading Racing Game
 * 
 * This application demonstrates:
 * - QThread-based multithreading (5 concurrent threads)
 * - Thread-safe communication using signals and slots
 * - Thread synchronization with QMutex
 * - The moveToThread pattern (Qt recommended approach)
 * 
 * Architecture:
 * - Each car runs in its own worker thread
 * - QMutex protects shared resources
 * - Signals/slots provide thread-safe GUI updates
 * - All GUI operations occur in the main thread
 * 
 * @see RacingGame
 * @see Car
 * @see CarWorker
 */

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    RacingGame game;
    game.show();
    
    return app.exec();
}
