/********************************************************************
============================================================================
 Name        : RiWidget.cpp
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
#include "RiWidget.h"

RiWidget::RiWidget(const RiWidget& in) : QObject(in.parent())
{
    this->widgetType = in.GetWidgetType();
    this->id = in.GetId();
    this->enabled = in.GetEnabled();
    this->command = in.GetCommand();
    this->onchangesend = in.GetOnChangeSend();
    this->onreleasesend = in.GetOnReleaseSend();
    this->onclicksend = in.GetOnClickSend();
    this->critic = in.GetCritic();
    this->img_pressed = in.GetImgPressed();
    this->img_released = in.GetImgReleased();
    this->img_disabled = in.GetImgDisabled();
    this->valuesNames = in.GetValuesNames();
    this->values = in.GetValues();
    this->type = in.GetType();
    this->range = in.GetRange();
    this->step = in.GetStep();
    this->initialValue = in.GetInitialValue();
    this->checked = in.GetChecked();
    this->square = in.GetSquare();
    this->commandX = in.GetCommandX();
    this->commandY = in.GetCommandY();
}



RiWidget::RiWidget(RiWidget::WidgetType widgetType,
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
                   QObject *parent) :
    QObject(parent),
    widgetType(widgetType),
    id(id),
    enabled(enabled),
    command(command),
    onchangesend(onchangesend),
    onreleasesend(onreleasesend),
    onclicksend(onclicksend),
    critic(critic),
    img_pressed(img_pressed),
    img_released(img_released),
    img_disabled(img_disabled),
    valuesNames(valuesNames),
    values(values),
    type(type),
    range(range),
    step(step),
    initialValue(initialValue),
    checked(checked),
    square(square),
    commandX(commandX),
    commandY(commandY)
{

}

RiWidget& RiWidget::operator = (const RiWidget& in)
{
    RiWidget d(in);
    this->widgetType = in.GetWidgetType();
    this->id = in.GetId();
    this->enabled = in.GetEnabled();
    this->command = in.GetCommand();
    this->onchangesend = in.GetOnChangeSend();
    this->onreleasesend = in.GetOnReleaseSend();
    this->onclicksend = in.GetOnClickSend();
    this->critic = in.GetCritic();
    this->img_pressed = in.GetImgPressed();
    this->img_released = in.GetImgReleased();
    this->img_disabled = in.GetImgDisabled();
    this->valuesNames = in.GetValuesNames();
    this->values = in.GetValues();
    this->type = in.GetType();
    this->range = in.GetRange();
    this->step = in.GetStep();
    this->initialValue = in.GetInitialValue();
    this->checked = in.GetChecked();
    this->square = in.GetSquare();
    this->commandX = in.GetCommandX();
    this->commandY = in.GetCommandY();
    return *this;
}

QString RiWidget::GetWidgetTypeStr()
{
    QString widgetType;
    switch(this->widgetType) {
        case (RiWidget::INPUT):
            widgetType = "Input";
            break;
        case (RiWidget::BUTTON):
            widgetType = "Button";
            break;
        case (RiWidget::BUTTONIMG):
            widgetType = "ButtonImg";
            break;
        case (RiWidget::SLIDER):
            widgetType = "Slider";
            break;
        case (RiWidget::SPINBOX):
            widgetType = "SpinBox";
            break;
        case (RiWidget::CHECKBOX):
            widgetType = "CheckBox";
            break;
        case (RiWidget::COMBOBOX):
            widgetType = "ComboBox";
            break;
        case (RiWidget::JOYSTICK):
            widgetType = "Joystick";
            break;
        case (RiWidget::RADIOBUTTONS):
            widgetType = "RadioButtons";
            break;
    }
    return widgetType;
}

/**
 * @brief RiWidget::SetEnabled
 * Activa o desactiva el widget.
 * @param enable true: activa, false: desactiva
 */
void RiWidget::SetEnabled(bool enable)
{
    if(enable) {
        this->enabled = "true";
    } else {
        this->enabled = "false";
    }
}
