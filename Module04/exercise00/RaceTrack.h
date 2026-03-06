#ifndef RACETRACK_H
#define RACETRACK_H

#include <QObject>

/**
 * @class RaceTrack
 * @brief Manages race track configuration and properties
 * 
 * Stores track dimensions, finish line position, and other track-related data.
 */
class RaceTrack : public QObject
{
    Q_OBJECT

public:
    explicit RaceTrack(QObject *parent = nullptr);

    // Accessors
    int finishLine() const { return m_finishLine; }
    int trackWidth() const { return m_trackWidth; }
    int trackHeight() const { return m_trackHeight; }
    int laneHeight() const { return m_laneHeight; }

    // Mutators
    void setFinishLine(int finishLine);
    void setTrackDimensions(int width, int height);

signals:
    void trackChanged();

private:
    int m_finishLine;   // Finish line position (pixels)
    int m_trackWidth;   // Track width
    int m_trackHeight;  // Track height
    int m_laneHeight;   // Lane height
};

#endif // RACETRACK_H
