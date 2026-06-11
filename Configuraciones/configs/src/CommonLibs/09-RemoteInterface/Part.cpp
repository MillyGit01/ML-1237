#include "Part.h"
#include <cmath>

namespace schema {

Part::Part(QString partId,
           QString schemaImage,
           uint imageWidthPX,
           uint imageHeightPX,
		   int xCenterPX,
		   int yCenterPX,
           double pixelsPerUnit,
           QObject *parent) :
    QObject(parent),
    partId(partId),
    schemaImage(schemaImage),
    imageWidthPX(imageWidthPX),
    imageHeightPX(imageHeightPX),
    xCenterPX(xCenterPX),
    yCenterPX(yCenterPX),
    pixelsPerUnit(pixelsPerUnit)
{
    this->accumulatedMessage = "";
}

Part::Part(const Part &in) : QObject(in.parent())
{
    this->partId = in.GetId();
    this->schemaImage = in.GetSchemaImage();
    this->imageWidthPX = in.GetImageWidthPX();
    this->imageHeightPX = in.GetImageHeightPX();
    this->xCenterPX = in.GetXCenterPX();
    this->yCenterPX = in.GetYCenterPX();
    this->pixelsPerUnit = in.GetPixelsPerUnit();
}

Part& Part::operator = (const Part& in)
{
    Part d(in);
    this->partId = in.GetId();
    this->schemaImage = in.GetSchemaImage();
    this->imageWidthPX = in.GetImageWidthPX();
    this->imageHeightPX = in.GetImageHeightPX();
    this->xCenterPX = in.GetXCenterPX();
    this->yCenterPX = in.GetYCenterPX();
    this->pixelsPerUnit = in.GetPixelsPerUnit();

    return *this;
}

/**
 * @brief Part::newXYDefect Envía un defecto cuadrado.
 * @param x Coordenada x del defecto desde origen de pieza, en las unidades de la pieza.
 * @param y Coordenada y del defecto desde origen de pieza, en las unidades de la pieza.
 * @param deltaX Ancho del defecto, en las unidades de la pieza.
 * @param deltaY Alto del defecto, en las unidades de la pieza.
 * @param cathegory Categoría del defecto: RED u ORANGE. Determina el color con el que se dibuja el defecto
 * @param identificador absoluto del defecto
 * @param labelText Etiqueta de texto a colocar cerca del defecto
 * @param labelColor Color de la etiqueta
 * @return Resultado del envío
 */
void Part::newXYDefect(const double x, const double y, const double deltaX, const double deltaY, const Part::Cathegory cathegory, const int defectId, const QString labelText, const QString labelColor)
{ 
    //calculamos las coordenadas y dimensiones del defecto respecto de la imagen del schema
    const double xSchema = (x * pixelsPerUnit + xCenterPX) / imageWidthPX * 100;
    const double ySchema = (y * pixelsPerUnit + yCenterPX) / imageHeightPX * 100;
    const double deltaXSchema = deltaX * pixelsPerUnit / imageWidthPX * 100;
    const double deltaYSchema = deltaY * pixelsPerUnit / imageHeightPX * 100;
    QString color;
    switch (cathegory) {
        case Part::RED:
            color = "red"; //poner aqui un buen color en formato #ff0000 o como sea
            break;
        case Part::ORANGE:
            color = "orange";
            break;
    }

    const QString xSchemaAttr = QString::number(xSchema, 'f', 2);
    const QString ySchemaAttr = QString::number(ySchema, 'f', 2);
    const QString deltaXSchemaAttr = QString::number(deltaXSchema, 'f', 2);
    const QString deltaYSchemaAttr = QString::number(deltaYSchema, 'f', 2);
	QString messageXYDefect = "<XYDefectRectangular x='%1' y='%2' deltaX='%3' deltaY='%4' color='%5' defect_id='%6' label_text='%7' label_color='%8'/>"; //y aqui ya vamos escribiendo el mensaje...
	messageXYDefect = messageXYDefect.arg(xSchemaAttr, ySchemaAttr, deltaXSchemaAttr, deltaYSchemaAttr, color, QString::number(defectId), labelText, labelColor);
    this->accumulatedMessage += messageXYDefect;

}

/**
 * @brief Part::newXYDefect Envía un defecto circular.
 * @param x Coordenada x del defecto desde origen de pieza, en las unidades de la pieza.
 * @param y Coordenada y del defecto desde origen de pieza, en las unidades de la pieza.
 * @param diameter Diámetro del defecto, en las unidades de la pieza.
 * @param cathegory Categoría del defecto: RED u ORANGE. Determina el color con el que se dibuja el defecto.
 * @param identificador absoluto del defecto
 * @param labelText Etiqueta de texto a colocar cerca del defecto
 * @param labelColor Color de la etiqueta
 */
void Part::newXYDefect(const double x, const double y, const double diameter, const Part::Cathegory cathegory, const int defectId, const QString labelText, const QString labelColor)
{
    //calculamos las coordenadas y dimensiones del defecto respecto de la imagen del schema
    const double xSchema = (x * pixelsPerUnit + xCenterPX) / imageWidthPX * 100;
    const double ySchema = (y * pixelsPerUnit + yCenterPX) / imageHeightPX * 100;
    //diferencio entre diametroX y diametroY para adaptarse mejor luego a la relación de aspecto de la imagen
    const double diameterXSchema = diameter * pixelsPerUnit / imageWidthPX * 100;
    const double diameterYSchema = diameter * pixelsPerUnit / imageHeightPX * 100;
    QString color;
    switch (cathegory) {
        case Part::RED:
            color = "red";
            break;
        case Part::ORANGE:
            color = "orange";
            break;
    }

    const QString xSchemaAttr = QString::number(xSchema, 'f', 2);
    const QString ySchemaAttr = QString::number(ySchema, 'f', 2);
    const QString diameterXSchemaAttr = QString::number(diameterXSchema, 'f', 2);
    const QString diameterYSchemaAttr = QString::number(diameterYSchema, 'f', 2);
	QString messageXYDefect = "<XYDefectCircular x='%1' y='%2' diameterX='%3' diameterY='%4' color='%5' defect_id='%6' label_text='%7' label_color='%8'/>"; //y aqui ya vamos escribiendo el mensaje...
	messageXYDefect = messageXYDefect.arg(xSchemaAttr, ySchemaAttr, diameterXSchemaAttr, diameterYSchemaAttr, color, QString::number(defectId), labelText, labelColor);
    this->accumulatedMessage += messageXYDefect;
}

/**
 * @brief Part::newPolarDefect Envía un defecto circular, pasándole coordenadas polares
 * @param r Distancia radial del defecto al origen de pieza. En porcentaje respecto a max(anchura,altura) de la pieza.
 * @param thetaRad Ángulo entre 0 y 2pi. En radianes.
 * @param diameter Diámetro del defecto. En porcentaje respecto a max(anchura,altura) de la pieza.
 * @param cathegory
 * @param identificador absoluto del defecto
 */
void Part::newPolarDefect(const double r, const double thetaRad, const double diameter, const Part::Cathegory cathegory, const int defectId)
{
    const double x = r * cos(thetaRad);
    const double y = r * sin(thetaRad);
	this->newXYDefect(x, y, diameter, cathegory, defectId);
}

/**
 * @brief Part::sendDefects Envía los defectos acumulados, bajo el identificador de la pieza.
 * @return
 */
int Part::sendDefects()
{
    this->accumulatedMessage = "<Part partId='%1' schemaId='%2'>" + this->accumulatedMessage + "</Part>";
	this->accumulatedMessage = this->accumulatedMessage.arg(this->partId, this->schemaImage);
    emit this->sendDefectsMsg(this->accumulatedMessage);
	this->accumulatedMessage = "";
	return 0;
}

/**
 * @brief Part::clearDefects Envía un mensaje sin defectos. La interfaz sobreescribe los defectos que había con nada.
 * @return
 */
int Part::clearDefects()
{
    this->accumulatedMessage = "";
    sendDefects();
    return 0;
}

}
