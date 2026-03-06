#include "RaceTrack.h"
#include <QDebug>

RaceTrack::RaceTrack(QObject *parent)
    : QObject(parent)
    , m_finishLine(800)    // 기본 결승선: 800픽셀
    , m_trackWidth(850)    // 기본 트랙 너비
    , m_trackHeight(400)   // 기본 트랙 높이
    , m_laneHeight(80)     // 기본 레인 높이
{
    qDebug() << "RaceTrack created with finish line at:" << m_finishLine;
}

void RaceTrack::setFinishLine(int finishLine)
{
    if (m_finishLine == finishLine) {
        return;  // Guard 조건
    }
    
    m_finishLine = finishLine;
    emit trackChanged();
    qDebug() << "Finish line set to:" << m_finishLine;
}

void RaceTrack::setTrackDimensions(int width, int height)
{
    m_trackWidth = width;
    m_trackHeight = height;
    emit trackChanged();
    qDebug() << "Track dimensions set to:" << width << "x" << height;
}
