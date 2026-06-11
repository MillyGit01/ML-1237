using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading.Tasks;
using System.IO;
using AT.cx.NET;
using OpenCvSharp;
using Emgu.CV.Structure;
using Emgu.CV;
using Emgu.CV.CvEnum;

namespace AT.cx.NET
{
    class AT_Common
    {

        public static cx_pixel_format cv2pf(DepthType cvType)
        {
            cx_pixel_format pf = cx_pixel_format.CX_PF_MONO_8;
            switch (cvType)
            {
                case DepthType.Cv8U: pf = cx_pixel_format.CX_PF_MONO_8; break;
                case DepthType.Cv16U: pf = cx_pixel_format.CX_PF_MONO_16; break;
                case DepthType.Cv32S: pf = cx_pixel_format.CX_PF_MONO_32; break;
                case DepthType.Cv32F: pf = cx_pixel_format.CX_PF_COORD3D_C32f; break;
                default:
                    throw (new ArgumentException("Invalid Parameter"));
            }
            return pf;
        }


        public static int Pf2channels(uint pixelFormat)
        {
            int channels;
            switch (pixelFormat)
            {
                case (uint)cx_pixel_format.CX_PF_MONO_8:
                case (uint)cx_pixel_format.CX_PF_COORD3D_C8: channels = 1; break;

                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC8:
                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC8_PLANAR: channels = 3; break;

                case (uint)cx_pixel_format.CX_PF_MONO_10:
                case (uint)cx_pixel_format.CX_PF_MONO_10p:
                case (uint)cx_pixel_format.CX_PF_MONO_12:
                case (uint)cx_pixel_format.CX_PF_MONO_12p:
                case (uint)cx_pixel_format.CX_PF_MONO_14:
                case (uint)cx_pixel_format.CX_PF_MONO_16:
                case (uint)cx_pixel_format.CX_PF_COORD3D_C12p:
                case (uint)cx_pixel_format.CX_PF_COORD3D_C16: channels = 1; break;

                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC16:
                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC16_PLANAR: channels = 3; break;

                case (uint)cx_pixel_format.CX_PF_MONO_32: channels = 1; break;

                case (uint)cx_pixel_format.CX_PF_COORD3D_C32f: channels = 1; break;

                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC32f:
                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC32f_PLANAR: channels = 3; break;
                default:
                    throw (new ArgumentException("Invalid Parameter"));
            }
            return channels;
        }

        public static int Pf2channels(string pixelFormat)
        {
            int channels;
            if (pixelFormat == cxBase.CX_PF_MONO_8_STR || pixelFormat == cxBase.CX_PF_COORD3D_C8_STR) channels = 1;
            else if (pixelFormat == cxBase.CX_PF_COORD3D_ABC8_STR || pixelFormat == cxBase.CX_PF_COORD3D_ABC8_PLANAR_STR) channels = 3;
            else if (pixelFormat == cxBase.CX_PF_MONO_10_STR ||
                        pixelFormat == cxBase.CX_PF_MONO_10p_STR ||
                        pixelFormat == cxBase.CX_PF_MONO_12_STR ||
                        pixelFormat == cxBase.CX_PF_MONO_12p_STR ||
                        pixelFormat == cxBase.CX_PF_MONO_14_STR ||
                        pixelFormat == cxBase.CX_PF_MONO_16_STR ||
                        pixelFormat == cxBase.CX_PF_COORD3D_C12p_STR ||
                        pixelFormat == cxBase.CX_PF_COORD3D_C16_STR
                        ) channels = 1;
            else if (pixelFormat == cxBase.CX_PF_COORD3D_ABC16_STR || pixelFormat == cxBase.CX_PF_COORD3D_ABC16_PLANAR_STR) channels = 3;
            else if (pixelFormat == cxBase.CX_PF_MONO_32_STR) channels = 1;
            else if (pixelFormat == cxBase.CX_PF_COORD3D_C32f_STR) channels = 1;
            else if (pixelFormat == cxBase.CX_PF_COORD3D_ABC32f_STR || pixelFormat == cxBase.CX_PF_COORD3D_ABC32f_PLANAR_STR) channels = 3;
            else
            {
                throw (new ArgumentException("pixelFormat", pixelFormat));
            }
            return channels;
        }

        public static string partTypeIDToStr(cx_buffer_part_type typeID)
        {
            string strTypeID = "";

            if (typeID == cx_buffer_part_type.CX_BUFFER_PART_TYPE_ID_UNDEFINED) strTypeID = "CX_BUFFER_PART_TYPE_ID_UNDEFINED";
            else if (typeID == cx_buffer_part_type.CX_BUFFER_PART_TYPE_ID_IMAGE2D) strTypeID = "CX_BUFFER_PART_TYPE_ID_IMAGE2D";
            else if (typeID == cx_buffer_part_type.CX_BUFFER_PART_TYPE_ID_TOKEN) strTypeID = "CX_BUFFER_PART_TYPE_ID_TOKEN";
            else if (typeID == cx_buffer_part_type.CX_BUFFER_PART_TYPE_ID_CHUNK) strTypeID = "CX_BUFFER_PART_TYPE_ID_CHUNK";
            else if (typeID == cx_buffer_part_type.CX_BUFFER_PART_TYPE_ID_CALIBIR) strTypeID = "CX_BUFFER_PART_TYPE_ID_CALIBIR";
            else if (typeID == cx_buffer_part_type.CX_BUFFER_PART_TYPE_ID_CALIB3D) strTypeID = "CX_BUFFER_PART_TYPE_ID_CALIB3D";
            else if (typeID == cx_buffer_part_type.CX_BUFFER_PART_TYPE_ID_CONFIG) strTypeID = "CX_BUFFER_PART_TYPE_ID_CONFIG";
            else strTypeID = "Unknown";

            return strTypeID;
        }

        public static string partPurposeIDToStr(cx_buffer_part_purpose purposeID)
        {
            string strPurposeID = "";

            if (purposeID == cx_buffer_part_purpose.CX_BUFFER_PART_PURPOSE_ID_UNDEFINED) strPurposeID = "CX_BUFFER_PART_PURPOSE_ID_UNDEFINED";
            else if (purposeID == cx_buffer_part_purpose.CX_BUFFER_PART_PURPOSE_ID_INTENSITY) strPurposeID = "CX_BUFFER_PART_PURPOSE_ID_INTENSITY";
            else if (purposeID == cx_buffer_part_purpose.CX_BUFFER_PART_PURPOSE_ID_INFRARED) strPurposeID = "CX_BUFFER_PART_PURPOSE_ID_INFRARED";
            else if (purposeID == cx_buffer_part_purpose.CX_BUFFER_PART_PURPOSE_ID_RANGE) strPurposeID = "CX_BUFFER_PART_PURPOSE_ID_RANGE";
            else if (purposeID == cx_buffer_part_purpose.CX_BUFFER_PART_PURPOSE_ID_REFLECTANCE) strPurposeID = "CX_BUFFER_PART_PURPOSE_ID_REFLECTANCE";
            else if (purposeID == cx_buffer_part_purpose.CX_BUFFER_PART_PURPOSE_ID_CONFIDENCE) strPurposeID = "CX_BUFFER_PART_PURPOSE_ID_CONFIDENCE";
            else if (purposeID == cx_buffer_part_purpose.CX_BUFFER_PART_PURPOSE_ID_SCATTER) strPurposeID = "CX_BUFFER_PART_PURPOSE_ID_SCATTER";
            else if (purposeID == cx_buffer_part_purpose.CX_BUFFER_PART_PURPOSE_ID_RANGE_AT_TOKEN) strPurposeID = "CX_BUFFER_PART_PURPOSE_ID_RANGE_AT_TOKEN";
            else if (purposeID == cx_buffer_part_purpose.CX_BUFFER_PART_PURPOSE_ID_METADATA) strPurposeID = "CX_BUFFER_PART_PURPOSE_ID_METADATA";
            else strPurposeID = "Unknown";

            return strPurposeID;
        }

        /** Load calibration from camera using internal buffer.
        We first try to load the new XML calibration format from "CalibrationFactory".
        If this Filetype is not available we try to load the old binary format from "UserData"
        */
        public static void downloadCalib(Device cam, Calib calib)
        {
            bool bErrorDownloadingFactoryCalib = false;
            try
            {
                string buffer;
                buffer = cam.downloadFileToBuffer("CalibrationFactory");
                calib.loadFromBuffer(buffer);
            }
            catch
            {
                bErrorDownloadingFactoryCalib = true;
            }

            if (bErrorDownloadingFactoryCalib)
            {
                try
                {
                    string buffer;
                    buffer = cam.downloadFileToBuffer("UserData");
                    calib.loadFromBuffer(buffer);
                }
                catch
                {
                    bErrorDownloadingFactoryCalib = true;
                }
            }
        }

        public static void updateCalibC6(Device cam, Calib calib, int regionId)
        {
            Variant val = 0;

            // set sensor size parameter from camera (requires for LUT_mode, binary calibration format does not include this parameter)
            System.Int64[] s_size = new System.Int64[2] { 0, 0 };
            cam.getParam("SensorWidth", val);
            s_size[0] = val;
            cam.getParam("SensorHeight", val);
            s_size[1] = val;
            val.set(s_size);
            calib.setParam(cx_3d_calib_param_t.CX_3D_PARAM_S_SZ, val);

            // set horizontal resolution reduction caused by sensor binning or decimation
            uint rrh = 1;
            try
            {
                cam.getParam("BinningHorizontal", val);
                if (((uint)val) > 0)
                    rrh *= val;
            }
            catch { }
            try
            {
                cam.getParam("DecimationHorizontal", val);
                if (((uint)val) > 0)
                    rrh *= val;
            }
            catch { }
            val.set(rrh);
            calib.setParam(cx_3d_calib_param_t.CX_3D_PARAM_S_RR_H, val);

            // set vertical resolution reduction caused by sensor binning or decimation
            uint rrv = 1;
            try
            {
                cam.getParam("BinningVertical", val);
                if (((uint)val) > 0)
                    rrv *= val;
            }
            catch { }
            try
            {
                cam.getParam("DecimationVertical", val);
                if (((uint)val) > 0)
                    rrv *= val;
            }
            catch { }
            val.set(rrv);
            calib.setParam(cx_3d_calib_param_t.CX_3D_PARAM_S_RR_V, val);

            // seclect extraction module belonging to given AOI
            long[] enumVals = { };
            val.get(ref enumVals);

            foreach (long enumVal in enumVals)
            {
                val.set(enumVal);
                cam.setParam("Scan3dExtractionSelector", val);

                cam.getParamInfo(cx_param_info.CX_PARAM_INFO_ENUM_INT_VALUE, "Scan3dExtractionSource", val);

                if ((long)val == regionId)
                {
                    cam.getParam("Scan3dCoordinateScale", val);
                    val = (double)val;
                    calib.setParam(cx_3d_calib_param_t.CX_3D_PARAM_RANGE_SCALE, val);

                    cam.getParam("Scan3dCoordinateOffset", val);
                    calib.setParam(cx_3d_calib_param_t.CX_3D_PARAM_RANGE_OFFSET, val);
                }
            }

            // set X offset in image space
            cam.getParam(cxCam.CX_CAM_IMAGE_OFFSET_X, val);
            calib.setParam(cx_3d_calib_param_t.CX_3D_PARAM_S_ROI_X, val);

            cam.getParam("RegionSelector", val);
            String storedRegionId = val;

            // select the AOI on the camera we want to read the parameter for
            //cam.setParam("RegionSelector", new Variant(regionId));

            // set image width, if reverse-x is true set negative
            bool reverseX = false;
            try
            {
                cam.getParam(cxCam.CX_CAM_IMAGE_REVERSE_X, val);
                reverseX = ((int)val == 0) ? false : true;
            }
            catch { }

            cam.getParam(cxCam.CX_CAM_IMAGE_WIDTH, val);
            int width = val;
            if (reverseX)
                width = -width;
            calib.setParam(cx_3d_calib_param_t.CX_3D_PARAM_S_ROI_W, new Variant(width));

            // set AOI height, if reverse-y is true set negative
            bool reverseY = false;
            try
            {
                cam.getParam(cxCam.CX_CAM_IMAGE_REVERSE_Y, val);
                reverseY = ((int)val == 0) ? false : true;
            }
            catch { }

            cam.getParam("Height", val);
            int roiHeight = val;
            if (reverseY)
                roiHeight = -roiHeight;
            calib.setParam(cx_3d_calib_param_t.CX_3D_PARAM_S_ROI_H, new Variant(roiHeight));

            cam.setParam("RegionSelector", new Variant(storedRegionId));
        }


        public static void printTargetInfo(Target target, StreamWriter sw)
        {
            Variant val = new Variant();

            sw.WriteLine("-------------------------------------------------------------------------------");
            target.getParam(cx_3d_target_param_t.CX_3D_PARAM_TARGET_NAME, val);
            String name = val;
            //os << "Name: " << name << endl;

            target.getParam(cx_3d_target_param_t.CX_3D_PARAM_TARGET_SN, val);
            String sensorSN = val;
            //os << "Serial Number: " << sensorSN << endl;

            target.getParam(cx_3d_target_param_t.CX_3D_PARAM_TARGET_DESCRIPTION, val);
            String descr = val;
            //os << "Description: " << descr << endl;

            target.getParam(cx_3d_target_param_t.CX_3D_PARAM_TARGET_TYPE, val);
            int targetType = val;
            //os << "Target: " << target << endl;

            target.getParam(cx_3d_target_param_t.CX_3D_PARAM_TARGET_STAT, val);
            double[] statArray = { };
            val.get(ref statArray);
            sw.WriteLine("Statistics:" + string.Join(", ", statArray));
            sw.WriteLine("-------------------------------------------------------------------------------");
            sw.Flush();
        }


        public static DepthType Pf2depth(uint pixelFormat)
        {
            DepthType cvType;
            switch (pixelFormat)
            {
                case (uint)cx_pixel_format.CX_PF_MONO_8:
                case (uint)cx_pixel_format.CX_PF_COORD3D_C8: cvType = DepthType.Cv8U; break;

                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC8:
                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC8_PLANAR: cvType = DepthType.Cv8U; break;

                case (uint)cx_pixel_format.CX_PF_MONO_10:
                case (uint)cx_pixel_format.CX_PF_MONO_10p:
                case (uint)cx_pixel_format.CX_PF_MONO_12:
                case (uint)cx_pixel_format.CX_PF_MONO_12p:
                case (uint)cx_pixel_format.CX_PF_MONO_14:
                case (uint)cx_pixel_format.CX_PF_MONO_16:
                case (uint)cx_pixel_format.CX_PF_COORD3D_C12p:
                case (uint)cx_pixel_format.CX_PF_COORD3D_C16: cvType = DepthType.Cv16U; break;

                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC16:
                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC16_PLANAR: cvType = DepthType.Cv16U; break;

                case (uint)cx_pixel_format.CX_PF_MONO_32: cvType = DepthType.Cv32S; break;

                case (uint)cx_pixel_format.CX_PF_COORD3D_C32f: cvType = DepthType.Cv32F; break;

                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC32f:
                case (uint)cx_pixel_format.CX_PF_COORD3D_ABC32f_PLANAR: cvType = DepthType.Cv32F; break;
                default:
                    throw (new ArgumentException("Invalid Parameter"));
            }
            return cvType;
        }


        public static void ShowPointCloud(Viz3d viz, PointCloud pc, string id, int flags, int colormap)
        {
            // create OpenCV object from point cloud, just reference to buffer
            Emgu.CV.Mat cloud = new Emgu.CV.Mat((int)pc.points.height(), (int)pc.points.width(), Pf2depth((uint)pc.points.pixelFormat()), Pf2channels((uint)pc.points.pixelFormat()), pc.points.data(), (int)pc.points.linePitch());
            // cloud.convertTo(cloud, CV_32FC3);
            Emgu.CV.Mat normals = new Emgu.CV.Mat((int)pc.normals.height(), (int)pc.normals.width(), Pf2depth((uint)pc.normals.pixelFormat()), Pf2channels((uint)pc.normals.pixelFormat()), pc.normals.data(), (int)pc.normals.linePitch());

            /*
            Emgu.CV.Mat colors = new Emgu.CV.Mat((int)pc.colors.height(), (int)pc.colors.width(), Pf2depth((uint)pc.colors.pixelFormat()), Pf2channels((uint)pc.colors.pixelFormat()), pc.colors.data(), (int)pc.colors.linePitch());
            if (colormap > 0)
            {
                Emgu.CV.Mat colors_map = new Emgu.CV.Mat();
                CvInvoke.ApplyColorMap(colors, colors_map, (Emgu.CV.CvEnum.ColorMapType)colormap - 1); // cv colormap definition starts from 0, we use 0 for grayscale
                CvInvoke.Swap(colors, colors_map);
            }
            */

            viz.SetBackgroundMeshLab();
            viz.ShowWidget(id + "_cs", new WCoordinateSystem(10.0));
            if (flags == 2)
            {
                throw new NotImplementedException("EmguCV doesn't implement the WCloud's constructor with normals.");
                //viz.ShowWidget(id, new WCloud(cloud, colors, normals));	// show with colors and normals
            }
            else if (flags == 1)
            {
                //viz.ShowWidget(id, new WCloud(cloud, colors));  // show without normals
            }
            else
            {
                Rgb ColorWhite = new Rgb(System.Drawing.Color.White);
                viz.ShowWidget(id, new WCloud(cloud, ColorWhite.MCvScalar)); //  show without colors and normals
            }
            //viz.SetRenderingProperty(id, cv::viz::SHADING, cv::viz::SHADING_PHONG);
        }

    }
}
