#ifndef ATPARAMETERS_H
#define ATPARAMETERS_H


#define AT_PARAM_LASER_POWER    "Std::LightBrightness"
#define AT_PARAM_EXPOSURE_TIME  "Std::ExposureTime"
#define AT_PARAM_AOI_OFFSET_Y   "Cust::AoiOffsetY"
#define AT_PARAM_AOI_HEIGHT     "Cust::AoiHeight"
#define AT_PARAM_FRAME_PERIOD   "Cust::FramePeriod"

#define AT_PARAM_WIDTH          "Std::Width"
#define AT_PARAM_ENCODER_VALUE  "Cust::TriggerCoord"

#define AT_DC0_ENABLE           "Cust::EnableDC0"
#define AT_DC1_ENABLE           "Cust::EnableDC1"
#define AT_DC2_ENABLE           "Cust::EnableDC2"
#define AT_PROFILES_PER_FRAME   "Cust::ProfilesPerFrame"
#define AT_AOIS_COUNT           "Cust::NumAois"

#define AT_CHUNK_MODE_ACTIVE    "Std::ChunkModeActive"
#define AT_PAYLOAD_SIZE			"Std::PayloadSize"

#define AT_RESET_FRAME_COUNT_COMMAND	"Cust::RstFrameCnt"
#define AT_RESET_ENCODER_COUNT_COMMAND	"Cust::ClearTriggerCoord"


#define SCAN_SETTING_CROP_WIDTH		"CropWidth"
#define SCAN_SETTING_CROP_OFFSET	"CropOffset"

#endif // ATPARAMETERS_H
