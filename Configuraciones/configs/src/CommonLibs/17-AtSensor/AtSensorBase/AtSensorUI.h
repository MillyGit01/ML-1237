/****************************************************************************
* Copyright (c) 2021  DSI PLUS                                              *
*                                                                           *
* All rights reserved.                                                      *
*                                                                           *
* Redistribution and use in source and/or binary forms, with or without     *
* modification, are NOT permitted without specific prior written permission.*
*                                                                           *
* Redistributions in binary form must reproduce the above copyright	        *
* notice, this list of conditions and the following disclaimer in the       *
* documentation and/or other materials provided with the distribution.      *
*                                                                           *
* Neither the name of DSI+ nor the names of its contributor                 *
* may be used to endorse or promote products derived from this              *
* software without specific prior written permission.                       *
*                                                                           *
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS       *
* "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT         *
* LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR     *
* A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT      *
* OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,     *
* SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT           *
* LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,     *
* DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON         *
* ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR        *
* TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF        *
* THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH      *
* DAMAGE.                                                                   *
 ****************************************************************************/

/**
 * @file AtSensorUI.h
 * @author Daniel Pérez García
 * @date 2020/05/20
 */
#ifndef ATSENSORUI_H
#define ATSENSORUI_H

#include <QWidget>
#include <cvb/ui/image_view.hpp>
#include <qwt_plot_curve.h>

namespace Ui { class AtSensorUI; }

class AtSensorCore;
class AtSensorUI : public QWidget
{
		Q_OBJECT

		AtSensorCore* mCore = nullptr;
		QTimer* mTimerUpdate = nullptr;
		int mRefreshTimeout_ms = 250;
		bool mUpdatingSpinBoxes = false;
	public:
		explicit AtSensorUI(AtSensorCore*  core, QWidget *parent = nullptr);
		~AtSensorUI();
		void setRefreshTimeot(int timeout_ms) { mRefreshTimeout_ms = timeout_ms; }

	private slots:
		void onUpdateViews();
		void onUpdateStartPoint(double value);
		void onConnect();
		void onDisconnect();
		void onSetupContextMenu(const QPoint&pos);

	private:
		void connectDoubleSpinBoxes();
		void disconnectDoubleSpinBoxes();
		void updateDoubleSpinBoxes();
		void plotCalibratedPoints(Cvb::ImagePtr img);
		void plotSensorData(Cvb::ImagePtr img);
		void updateSensorInfo();
        void setupWidgets();

	private:
		Ui::AtSensorUI *ui;
		QScopedPointer<Cvb::UI::ImageView> view;
		QwtPlotCurve* mCurve;
		QwtPlot* mPlot;

};

#endif // ATSENSORUI_H
