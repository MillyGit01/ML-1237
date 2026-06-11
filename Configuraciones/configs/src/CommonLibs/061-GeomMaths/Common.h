#ifndef COMMON_H
#define COMMON_H

#define XML_PATH_MEASUREMENT_PLUGINS_PATH "PluginPath#MeasurementPlugins#Configuration"
#define XML_PATH_MEASUREMENT_PLUGINS "Measurement#MeasurementPlugins#Configuration"
#define XML_PATH_CAM_PLUGINS_PATH  "PluginPath#CamPlugins#Configuration"
#define XML_PATH_CAM_PLUGINS       "Scan#CamPlugins#Configuration"
#define XML_PATH_WORKINGMODE_PLUGINS_PATH  "PluginPath#WorkingModePlugins#Configuration"
#define XML_PATH_WORKINGMODE_PLUGINS       "WorkingMode#WorkingModePlugins#Configuration"

#define PI 3.1415926535897932384626434

#define VIRTUAL_ENTITIES_ID_LIMIT 1000

#define XCOOR 0x01  //Estas antes indican los ejes que conforman un plano o dimension de medicion, para restringir planos de medicion.
#define YCOOR 0x02
#define ZCOOR 0x04

#define SIN_ERROR   0
#define NO_CALC_ERROR 0
#define FILE_NO_ERROR		0

#define ENTITY_SAVE_BREPFILE    1

#define FILE_NOT_FOUND		-1
#define FILE_XML_PARSER		-2
#define FILE_CAD_READER		-3
#define FILE_MATCHING		-4
#define FILE_MEASUREMENTS	-5
#define FILE_NO_WRITABLE    -6
#define FILE_EMPTY          -7
#define FILE_INVALID_CAD    -8
#define FILE_INVALID_FORMAT -9
#define FILE_INVALID_SENSOR -10

#define INVALID_PARAMS      -20

#define MEASUREMENT_ERROR   -30
#define MEASUREMENT_NOT_ENOUGH_ENTITIES -31
#define MEASUREMENT_UNKNOWN_MEASUREMENT -32
#define MEASUREMENT_INVALID_ENTITY      -33
#define MEASUREMENT_ENTITY_ERROR        -34
#define MEASUREMENT_INVALID_CRITERION   -35
#define MEASUREMENT_ABORTED             -36

#define MATCHING_NOT_ENOUGH_POINTS      -50
#define MATCHING_DATA_BAD_FORMED        -51
#define MATCHING_INVALID_ALGORITHM      -52
#define MATCHING_NOT_COMPLETED          -53

#define SAVING_DATA_ERROR               -70

#define INVALID_INDEX                   -100

#define VALID_AXIS_X 0x1
#define VALID_AXIS_Y 0x2
#define VALID_AXIS_Z 0x4

#endif // COMMON_H
