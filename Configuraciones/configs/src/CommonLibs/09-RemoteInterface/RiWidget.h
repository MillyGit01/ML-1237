/********************************************************************
============================================================================
 Name        : RiWidget.h
 Author      : jorge (DSI+), miguel (CIN Galicia)
 Version     : 1.0
 Date		 : 2019-09-24
 Copyright   : 2019 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2019, DSI+

All rights reserved.

Redistribution and use in source and/or binary forms, with or without
modification, are NOT permitted without specific prior written permission.

Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

Neither the name of DSI+ nor the names of its contributors
may be used to endorse or promote products derived from this
software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
DAMAGE.

********************************************************************/
#ifndef RIWIDGET_H
#define RIWIDGET_H

#include <QObject>

/**
 * @brief The RiWidget class Clase base para la gestión de un widget dentro de los Schema.
 */
class RiWidget : public QObject
{
    Q_OBJECT
public:
    enum WidgetType{INPUT=0,
                    SPINBOX,
                    SLIDER,
                    CHECKBOX,
                    COMBOBOX,
                    RADIOBUTTONS,
                    BUTTON,
                    BUTTONIMG,
                    JOYSTICK};
    //constructor general, chapuza
    explicit RiWidget(  RiWidget::WidgetType widgetType,
                        QString id,
                        QString enabled,
                        QString command,
                        QString onchangesend,
                        QString onreleasesend,
                        QString onclicksend,
                        QString critic,
                        QString img_pressed,
                        QString img_released,
                        QString img_disabled,
                        QString valuesNames,
                        QString values,
                        QString type,
                        QString range,
                        QString step,
                        QString initialValue,
                        QString checked,
                        QString square,
                        QString commandX,
                        QString commandY,
                        QObject *parent = nullptr);

    explicit RiWidget(const RiWidget&);
    ~RiWidget(){}

    WidgetType GetWidgetType() const {return this->widgetType;}
public:
    QString GetId() const {return this->id;}
    QString GetEnabled() const {return this->enabled;}
    QString GetCommand() const {return this->command;}
    QString GetOnChangeSend() const {return this->onchangesend;}
    QString GetOnReleaseSend() const {return this->onreleasesend;}
    QString GetOnClickSend() const {return this->onclicksend;}
    QString GetCritic() const {return this->critic;}
    QString GetImgPressed() const {return this->img_pressed;}
    QString GetImgReleased() const {return this->img_released;}
    QString GetImgDisabled() const {return this->img_disabled;}
    QString GetValuesNames() const {return this->valuesNames;}
    QString GetValues() const {return this->values;}
    QString GetType() const {return this->type;}
    QString GetRange() const {return this->range;}
    QString GetStep() const {return this->step;}
    QString GetInitialValue() const {return this->initialValue;}
    QString GetChecked() const {return this->checked;}
    QString GetSquare() const {return this->square;}
    QString GetCommandX() const {return this->commandX;}
    QString GetCommandY() const {return this->commandY;}

    QString GetWidgetTypeStr();

    void SetEnabled(bool enable);

    void SetValuesNames(QString valuesNames) {this->valuesNames = valuesNames;}
    void SetValues(QString values) {this->values = values;}

    RiWidget& operator = (const RiWidget& in);

signals:

public slots:

private:
    WidgetType widgetType;
    QString id;
    QString enabled;
    QString command;
    QString onchangesend;
    QString onreleasesend;
    QString onclicksend;
    QString critic;
    QString img_pressed;
    QString img_released;
    QString img_disabled;
    QString valuesNames;
    QString values;
    QString type;
    QString range;
    QString step;
    QString initialValue;
    QString checked;
    QString square;
    QString commandX;
    QString commandY;
};

#endif // RIWIDGET_H
