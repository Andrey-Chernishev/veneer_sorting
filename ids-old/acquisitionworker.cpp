/*!
 * Copyright (C) 2020 - 2025, IDS Imaging Development Systems GmbH.
 *
 * The information in this document is subject to change without
 * notice and should not be construed as a commitment by IDS Imaging Development Systems GmbH.
 * IDS Imaging Development Systems GmbH does not assume any responsibility
 * for any errors that may appear in this document.
 *
 * This document, or source code, is provided solely as an example
 * of how to utilize IDS Imaging Development Systems GmbH software libraries in a sample application.
 * IDS Imaging Development Systems GmbH does not assume any responsibility
 * for the use or reliability of any portion of this document.
 *
 * General permission to copy or modify is hereby granted.
 */

#include "acquisitionworker.h"

#include <utility>
#include <peak/common/peak_common_structs.hpp>
#include <peak/data_stream/peak_data_stream.hpp>

#include <QDebug>
#include <QImage>
#include <QThread>

AcquisitionWorker::WorkerState AcquisitionWorker::currentState()
{
    return m_state;
}

void AcquisitionWorker::Start()
{
    m_state = RUNNING;

    while (m_state == RUNNING)
    {
        try
        {
            qDebug() << "=== 0" << m_dataStream->NumBuffersAnnounced();
            // get buffer from device's datastream
            auto buffer = m_dataStream->WaitForFinishedBuffer(peak::core::Timeout::INFINITE_TIMEOUT);
            // auto buffer = m_dataStream->WaitForFinishedBuffer(5000);
            qDebug() << "=== 00";

            // if a buffer was received, emit signal and increase the frame counter
            if (buffer)
            {
                qDebug() << "=== 1" << buffer->Size() << buffer->IsIncomplete() ;
                // emit bufferReceived(buffer);
                ++m_frameCounter;
                qDebug() << "=== 2";
                emit counterChanged(m_frameCounter, m_errorCounter);
                qDebug() << "=== 3";
            }
        }
        catch (const std::exception& e)
        {
            qDebug() << "[AcquisitionWorker] EXCEPTION 0: " << e.what();
            qDebug() << "=== 4";
            // if there was an exception during running image acquisition, increase the error counter
            if (m_state == RUNNING)
            {
                qDebug() << "[AcquisitionWorker] EXCEPTION: " << e.what();
                ++m_errorCounter;
                emit counterChanged(m_frameCounter, m_errorCounter);
            }
        }
        qDebug() << "=== 5";

        // while the worker is paused, wait...
        while (m_state == PAUSED)
        {
            qDebug() << "=== 6";
            QThread::msleep(50);
        }
    }
    qDebug() << "[AcquisitionWorker] acquisition worker stopped";
}

void AcquisitionWorker::SetDataStream(std::shared_ptr<peak::core::DataStream> dataStream)
{
    m_dataStream = std::move(dataStream);
}

void AcquisitionWorker::Stop()
{
    m_state = IDLE;
}

void AcquisitionWorker::Pause()
{
    m_state = PAUSED;
}

void AcquisitionWorker::Resume()
{
    m_state = RUNNING;
}
