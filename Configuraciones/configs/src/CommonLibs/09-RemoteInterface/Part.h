#ifndef PART_H
#define PART_H

#include <QObject>

namespace schema {

class Part : public QObject
{
    Q_OBJECT
public:
    enum Cathegory{RED=0, ORANGE};
	explicit Part(QString partId, QString schemaImage, uint imageWidthPX, uint imageHeightPX, int xCenterPX, int yCenterPX, double pixelsPerUnit, QObject *parent = nullptr);
    explicit Part(const Part&);
    ~Part(){}
	void newXYDefect(const double x, const double y, const double deltaX, const double deltaY, const Part::Cathegory cathegory, const int defectId = -1, const QString labelText = "", const QString labelColor = "red");
	void newXYDefect(const double x, const double y, const double diameter, const Part::Cathegory cathegory, const int defectId = -1, const QString labelText = "", const QString labelColor = "red");
	void newPolarDefect(const double r, const double thetaRad, const double diameter, const Part::Cathegory cathegory, const int defectId = -1);
    int sendDefects();
    int clearDefects();

    QString GetId() const {return this->partId;}
    QString GetSchemaImage() const {return this->schemaImage;}
    uint GetImageWidthPX() const {return this->imageWidthPX;}
    uint GetImageHeightPX() const {return this->imageHeightPX;}
	int GetXCenterPX() const {return this->xCenterPX;}
	int GetYCenterPX() const {return this->yCenterPX;}
    double GetPixelsPerUnit() const {return this->pixelsPerUnit;}

    Part& operator = (const Part& in);

private:
    QString partId; ///identificador único de pieza
    QString schemaImage; ///debe coincidir con el nombre del schema en el .ric
    uint imageWidthPX; ///ancho de la imagen en pixeles
    uint imageHeightPX;
	int xCenterPX; ///pixel en el que se ubica el centro de la pieza, referido a la imagen del schema
	int yCenterPX;
    double pixelsPerUnit; ///si la pieza mide 100mm de ancho y en la imagen ocupa 600px de ancho, entonces esto debe valer 6

    QString accumulatedMessage;

signals:
    int sendDefectsMsg(QString message); ///debería mandar el mensaje acumulado con las coordenadas y tamaños en porcentajes
};

}

#endif // PART_H
