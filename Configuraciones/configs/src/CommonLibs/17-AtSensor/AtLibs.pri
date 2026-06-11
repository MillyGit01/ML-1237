unix{
    AT_LIBS_PATH = "/opt/cvb"

    INCLUDEPATH+= $${AT_LIBS_PATH}/include $${AT_LIBS_PATH}/include/qt

    LIBS+= -L$${AT_LIBS_PATH}/lib
    LIBS+=   \
            -lCVCDriver \
            -lCVCore \
            -lCVCore3D \
            -lCVCUtilities \
            -lCVGenApi \
            -lCVFactory \
            -lCVCImg \
            -lArithmetic \
            -lCVBase \
            -lCVCBlob \
            -lCVCEdge \
            -lCVCFile \
            -lCVGevServer \
            -lCVMatch3D \
            -lCVMetric \
            -lCVRegistry \
            -lCVUAL \
            -letBayerToRGB \
            -ldl
}



win32{
    AT_LIBS_PATH = "D:\msys64\home\mario\STEMMER IMAGING\Common Vision Blox"


    INCLUDEPATH+=   "$${AT_LIBS_PATH}/Lib/C" \
                    "$${AT_LIBS_PATH}/Qt"

    LIBS+= -L"$${AT_LIBS_PATH}"
    LIBS+=   \
            -lCVCDriver \
            -lCVCore \
            -lCVCore3D \
            -lCVCUtilities \
            -lCVGenApi \
            -lCVFactory \
            -lCVCImg \
#            -lArithmetic \
            -lCVBase_v1_2 \
#            -lCVCBlob \
#            -lCVCEdge \
#            -lCVCFile \
#            -lCVGevServer \
#            -lCVMatch3D \
#            -lCVMetric \
    #        -lCVRegistry \
#            -lCVUAL \
#            -letBayerToRGB \
    #        -ldl


}

