/********************************************************************
============================================================================
 Name        : RemoteInterface_common.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : %{CurrentDate} %DATE%-%MONTH%-%YEAR%
 Copyright   : %YEAR% DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) %YEAR%, DSI+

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
#ifndef REMOTEINTERFACE_COMMON_H
#define REMOTEINTERFACE_COMMON_H

#define DATETIME_FORMAT "yyyy-MM-dd hh:mm:ss"

#define RI_NO_ERROR 0
#define RI_INCONSISTENT_DATA -1
#define RI_USERCONFIGFILENAME_FAILED -2
#define RI_SOCKETSERVER_START_FAIL -3
#define RI_PASS_FILENAME_NOT_FOUND -4
#define RI_PASS_NO_VALID_USERS -5
#define RI_USER_CONFIG_FILE_HAS_ERRORS -6
#define RI_USER_CONFIG_FILE_EMPTY -7

#define BASIC_RI_XML_PATH "DSIremoteInterface#Configuration"
#define ATTR_RI_VERSION "version"
#define ATTR_RI_NAME "name"

    #define TAG_SERVER "Server"
        #define TAG_SOCKET_PORT "SocketPort"
        #define TAG_WEB_PORT "webport"
        #define TAG_SERVER_ADDRESS "serveraddress"
        #define TAG_MAX_SESSIONS "maxsessions"
        #define TAG_CERTIFICATE_PATH "certificatepath"
        #define TAG_PRIVATE_KEY_PATH "privatekeypath"
        #define TAG_SQLITE_DATABASE_PATH "sqlitedatabasepath"
    #define TAG_PASS_FILENAME "PassFilename"
    #define TAG_DOCS "docs"
        #define TAG_WEB_DOCS_PATH "webdocspath"
        #define TAG_CONFIG_PATH "configpath"
        #define TAG_CONFIG_NAME "configname"
    #define TAG_DATA "data"
        #define TAG_XSIGNAL "xsignal"
        #define TAG_YSIGNAL "ysignal"
        #define TAG_XYSIGNAL "xysignal"
            #define ATTR_ID "id"
            #define ATTR_NAME "name"
            #define ATTR_UNITS "units"
            #define ATTR_SCALE_RANGE "scale_range"
            #define ATTR_RANGE "range"
            #define ATTR_NOMINAL "nominal"
            #define ATTR_SYMBOL "symbol"
    #define TAG_PARTS "Parts"
        #define TAG_PART "Part"
            #define ATTR_SCHEMA_ID "schemaid"
            #define ATTR_IMAGE_WIDTH_PX "imagewidthpx"
            #define ATTR_IMAGE_HEIGHT_PX "imageheightpx"
//            #define ATTR_PART_WIDTH_PX "partwidthpx"
//            #define ATTR_PART_HEIGHT_PX "partheightpx"
            #define ATTR_X_CENTER_PX "xcenterpx"
            #define ATTR_Y_CENTER_PX "ycenterpx"
            #define ATTR_PIXELS_PER_UNIT "pixelsperunit"
    #define TAG_INTERACTIVE_TABLES "interactivetables"
        #define TAG_INTERACTIVE_TABLE "interactivetable"
    #define TAG_WIDGETS "Widgets"
        #define TAG_INPUT "Input"
        #define TAG_SPINBOX "SpinBox"
        #define TAG_SLIDER "Slider"
        #define TAG_CHECKBOX "CheckBox"
        #define TAG_COMBOBOX "ComboBox"
        #define TAG_RADIOBUTTONS "RadioButtons"
        #define TAG_BUTTON "Button"
        #define TAG_BUTTONIMG "ButtonImg"
        #define TAG_JOYSTICK "Joystick"
            #define ATTR_ENABLED "enabled"
            #define ATTR_COMMAND "command"
            #define ATTR_ONCHANGESEND "onchangesend"
            #define ATTR_ONRELEASESEND "onreleasesend"
            #define ATTR_ONCLICKSEND "onclicksend"
            #define ATTR_CRITIC "critic"
            #define ATTR_IMG_PRESSED "img_pressed"
            #define ATTR_IMG_RELEASED "img_released"
            #define ATTR_IMG_DISABLED "img_disabled"
            #define ATTR_VALUESNAMES "valuesnames"
            #define ATTR_VALUES "values"
            #define ATTR_TYPE "type"
            #define ATTR_RANGE "range"
            #define ATTR_STEP "step"
            #define ATTR_INITIALVALUE "initialvalue"
            #define ATTR_CHECKED "checked"
            #define ATTR_SQUARE "square"
            #define ATTR_COMMANDX "commandx"
            #define ATTR_COMMANDY "commandy"
    #define TAG_CONTROL "control"
            #define ATTR_VALUE "value"

#define TAG_UC_BASE "DSIremoteInterfaceClient"

//Estados a enviar desde el servidor al cliente cuando se produce un error.
#define STATUS_ACCESS_DENIED "AccessDenied"
#define STATUS_INVALID_MESSAGE "InvalidMessage"
#define STATUS_USER_CONFIGURATION_FAILED "UserConfigurationFailed"
#define STATUS_INVALID_COMMAND "InvalidCommand"

#endif //REMOTEINTERFACE_COMMON_H
