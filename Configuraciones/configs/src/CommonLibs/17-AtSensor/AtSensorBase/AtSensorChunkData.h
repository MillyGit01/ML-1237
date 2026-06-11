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
 * @file AtSensorChunkData.h
 * @author Daniel Pérez García
 * @date 2020/10/06
 */


#pragma once

#include <QObject>
#include <QDebug>
#include <cvb/_cexports/c_img.h>
#include <cvb/device_factory.hpp>

#define CHUNKACQINFO_TRIGGERSTATUS_BIT_TRIGGER_OVERRUN 0x01
#define CHUNKACQINFO_TRIGGERSTATUS_BIT_RESOLVER_CNT_UP 0x02
#define CHUNKACQINFO_TRIGGERSTATUS_BIT_IN0 0x10
#define CHUNKACQINFO_TRIGGERSTATUS_BIT_IN1 0x20
#define CHUNKACQINFO_TRIGGERSTATUS_BIT_OUT0 0x40
#define CHUNKACQINFO_TRIGGERSTATUS_BIT_OUT1 0x80

#define CHUNKIMAGEINFO_FLAG_BIT_START_FRAME 0x01
#define CHUNKIMAGEINFO_FLAG_BIT_STOP_FRAME 0x02
#define CHUNKIMAGEINFO_FLAG_BIT_BUFFER_OVERRUN 0x04

//!
//! \brief The AtSensorChunkData class
//! Clase para la deserialización del chunk del sensor At
//!
class AtSensorChunkData
{
	public:
#pragma pack(push)
#pragma pack(1)
		struct AcqInfo
		{
				// TimeStamp
				unsigned int timeStamp64L;
				unsigned int timeStamp64H;

				// Profile count
				unsigned int frameCnt;

				// Encoder count
				signed int triggerCoord;

				//Trigger status
				unsigned char triggerStatus;

				// I/O Status
				unsigned short DAC;
				unsigned short ADC;
				unsigned char INT_idx;

				// Aoi
				unsigned char AOI_idx;
				unsigned short AOI_ys;
				unsigned short AOI_dy;
				unsigned short AOI_xs;
				unsigned short AOI_trsh;
				unsigned char AOI_alg;
		};

	   struct ImageInfo
		{
				unsigned int mSizeYReal;
				unsigned int numChunkAcqInfo;
				unsigned int flag;
		};

		struct Descriptor
		{
				unsigned int descriptor;
				unsigned int length;
		};

#pragma pack(pop)

	public:

		//!
		//! \brief Deserialize
		//! Función para interpretar la información extra del sensor por frame
		//! \param in
		//! \param payload
		//! \note Ver manual AT página 58
		//! \return
		//!
		static QList<AcqInfo> Deserialize(Cvb::ImagePtr in, int payload)
		{

			Cvb::LinearAccessData linear = in->Plane(0).LinearAccess();

			std::uint8_t* base = (std::uint8_t*) linear.BasePtr() + payload - sizeof(Descriptor);


			Descriptor imageInfoDescriptor;
			memcpy((void*)&imageInfoDescriptor,(void*)base, sizeof (Descriptor));


			ImageInfo imageInfo;
			base = base - sizeof(ImageInfo);
			memcpy((void*)&imageInfo,(void*)base, sizeof(ImageInfo));

			Descriptor acqInfoDescriptor;
			base = base - sizeof(acqInfoDescriptor);
			memcpy((void*)&acqInfoDescriptor,(void*)base, sizeof(Descriptor));

			QList<AcqInfo> acqInfo;
			base = base - sizeof(AcqInfo) * imageInfo.numChunkAcqInfo;

			for(uint i = 0; i < imageInfo.numChunkAcqInfo; i++)
			{
				AcqInfo acq;
				memcpy((void*)&acq,(void*)(base + sizeof (AcqInfo)*i), sizeof (AcqInfo));
				acqInfo.append(acq);
			}

			base = base + sizeof (AcqInfo);

			return acqInfo;
		};
};
