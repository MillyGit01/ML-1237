/*****************************************************************************
 Filename    : Defines.h
 Class       : %{Cpp:License:ClassName}
 Author      : Sara López Cuesta (DSI+)
 Version     : 1.0
 Date        : 25/5/2021
 Copyright   : 2021 DSI+
 WEB         : http://www.dsiplus.es
 Description :
==============================================================================
* Copyright (c) 2021   DSI PLUS                                              *
*                                                                            *
* All rights reserved.                                                       *
*                                                                            *
* Redistribution and use in source and/or binary forms, with or without      *
* modification, are NOT permitted without specific prior written permission. *
*                                                                            *
* Redistributions in binary form must reproduce the above copyright	     *
* notice, this list of conditions and the following disclaimer in the        *
* documentation and/or other materials provided with the distribution.       *
*                                                                            *
* Neither the name of DSI+ nor the names of its contributor                  *
* may be used to endorse or promote products derived from this               *
* software without specific prior written permission.                        *
*                                                                            *
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS        *
* "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT          *
* LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR      *
* A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT       *
* OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,      *
* SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT            *
* LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,      *
* DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON          *
* ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR         *
* TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF         *
* THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH       *
* DAMAGE.                                                                    *
******************************************************************************/
#ifndef DEFINES_H
#define DEFINES_H

// Measurement Types
#define DISK_PORE_INSPECTION_HORIZONTAL_SURFACE "DpiHorizontalSurface"
#define DISK_PORE_INSPECTION_VERTICAL_SURFACE "DpiVerticalSurface"
#define DISK_PORE_INSPECTION_CORNER_SURFACE "DpiCornerSurface"
#define DISK_PORE_INSPECTION_SLOT_SURFACE "DpiSlotSurface"
#define DISK_PORE_INSPECTION_GRILLE_SURFACE "DpiGrilleSurface"
#define DISK_PORE_INSPECTION_SIMPLE_CORNER_SURFACE "DpiSimpleCornerSurface"
#define DISK_PORE_INSPECTION_RAW_SURFACE "DpiRawSurface"
#define DISK_PORE_INSPECTION_HOLE_METER "DpiHoleMeter"  // El nombre de la macro no tiene sentido pero se mantiene la coherencia con el resto de macros

// Common
#define DEBUG_FULL  false
#define OPTION_RMIN	 "rmin"
#define OPTION_RMAX	 "rmax"
#define OPTION_ZMIN	 "zmin"
#define OPTION_ZMAX	 "zmax"
#define RADIUS  0
#define X       0
#define ANGLE   1
#define Y       1
#define Z       2
#define W       3

// DpiPositionCorrector
#define OPTION_ZMIN_CORR "zcorrection_zmin"
#define OPTION_ZMAX_CORR "zcorrection_zmax"
#define OPTION_RMIN_CORR "zcorrection_rmin"
#define OPTION_RMAX_CORR "zcorrection_rmax"
#define OPTION_ZVALUE_CORR "zcorrection_value"
#define OPTION_ZOFFSET_CORR "zcorrection_offset"

// DpiHorizontalSurface
#define OPTION_HOLES   "holes"
#define OPTION_PORE_CONF	 "DpiPoreDetectorConfig"
#define OPTION_Z_CORRECTION_CONF	 "DpiPositionCorrectorConfig"
#define OPTION_HOLE_CONF "DpiHoleDetectorConfig"

// DpiCornerSurface
#define inicio_esquina1 "inicio_esquina1"
#define fin_esquina1 "fin_esquina1"
#define inicio_arista1 "inicio_arista1"
#define fin_arista1 "fin_arista1"
#define inicio_esquina2 "inicio_esquina2"
#define fin_esquina2 "fin_esquina2"
#define inicio_arista2 "inicio_arista2"
#define fin_arista2 "fin_arista2"
#define invert "invert"
#define OPTION_PLANO_X "plano_x"
#define OPTION_PLANO_Y "plano_y"
#define OPTION_PLANO_Z "plano_z"
#define OPTION_PUNTO_X "punto_x"
#define OPTION_PUNTO_Y "punto_y"
#define OPTION_PUNTO_Z "punto_z"
#define OPTION_PIXEL_SEMILLA "option_pixel_semilla"
#define OPTION_SEARCH_SLOTS "seach_slots"
#define OPTION_RECTIFICA "rectificar"
#define OPTION_SLOT_CONF "DpiSlotDetectorConfig"
#define OPTION_FISSURE_CONF "DpiFissureDetectorConfig"
#define OPTION_CORNER_CONF "DpiCornerDetectorConfig"
#define OPTION_READ_DEPTH "RDLimit"
#define OPTION_READ_DIAMETER "RDiaLimit"
#define OPTION_OR_DEPTH "ODLimit"
#define OPTION_INVERT_PLANE "invert_plane"
#define OPTION_COORRECTION_ENABLE "z_correction"
#define OPTION_FISSURE_ON "fissure_on"
#define OPTION_SEARCH_HOLEs "search_holes"

// DpiHoleMeter
#define OPTION_MIN_NUMBER_PROFILES "min_number_profiles"
#define OPTION_EXPECTED_HOLES "expected_holes"
#define OPTION_EXPECTED_BIG_HOLES "expected_big_holes"
#define OPTION_BIG_HOLES_DIAM "big_holes_diam"
#define OPTION_RADII_LINEAR_TRANS_COEFF_A "radii_linear_trans_coeff_a"
#define OPTION_RADII_LINEAR_TRANS_COEFF_B "radii_linear_trans_coeff_b"
#define OPTION_COL_SCAN_START "col_scan_start"
#define OPTION_COL_SCAN_END "col_scan_end"
#define OPTION_COL_SCAN_MID_PROFILE "col_scan_mid_profile"
#define OPTION_RANGES_FOR_PLANE_FIT "ranges_for_plane_fit"
#define OPTION_RADII_BOUNDS_START "radii_bounds_start"
#define OPTION_RADII_BOUNDS_END "radii_bounds_end"
#define OPTION_HOLE_MARGIN "hole_margin"

#endif // DEFINES_H
