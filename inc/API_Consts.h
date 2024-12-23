/*                  Copyright Eleven Engineering 2014                         */
/** \file API_Consts.h
 *  \brief Contains system-wide enumerations and constants related to the API
 *  handle system used in the RegArray.
 */
#ifndef SKAA_COMMON_API_CONSTS_H
#define SKAA_COMMON_API_CONSTS_H

#include "ApiTypes.h"

enum class RegIndex : std::size_t {
hCMD = 0,
hPLS = 1,
hVOL = 2,
hEQS = 3,
hTRP = 4,
hBAT = 5,
hDAT = 6,
hTTM = 7,
hSSL = 8,
gAUP = 9,
gCFG = 10,
gRMP = 11,
gIRQ = 12,
gIRE = 13,
gTXM = 14,
gTHI = 15,
gTHV = 16,
gTSV = 17,
gTN0 = 18,
gTN1 = 19,
gTN2 = 20,
gTN3 = 21,
hMD0 = 22,
hMD1 = 23,
hMD2 = 24,
hMD3 = 25,
hMD4 = 26,
hMD5 = 27,
hMD6 = 28,
hMD7 = 29,
gFBD = 30,
hREQ = 31,
hREA = 32,
hSYN = 33,
gMOD = 34,
gPWR = 35,
gVOF = 36,
hMUT = 37,
gTN4 = 38,
gTN5 = 39,
gTN6 = 40,
gTN7 = 41,
gDLY = 42,
hUSR = 43,
gLST = 44,
gFIN = 45,
gLPP = 46,
gDC0 = 47,
gDC1 = 48,
gCSR = 49,
gRES = 50,
gDIF = 51,
gRSI = 52,
mGLP = 64,
mGLS = 65,
mGT0 = 66,
mGT1 = 67,
mGT2 = 68,
mGT3 = 69,
mGT4 = 70,
mGT5 = 71,
mGT6 = 72,
mGT7 = 73,
mGT8 = 74,
mGT9 = 75,
mSKB = 76,
mCMD = 77,
mCN0 = 78,
mCN1 = 79,
mCN2 = 80,
mCN3 = 81,
nVOL = 82,
nVTR = 83,
nRAU = 84,
nRAL = 85,
nRHI = 86,
nRXD = 87,
nPDS = 88,
nSKU = 89,
nIRQ = 90,
nIRE = 91,
nSTE = 92,
nRHV = 93,
nRSV = 94,
nPST = 95,
nRN0 = 96,
nRN1 = 97,
nRN2 = 98,
nRN3 = 99,
nAVL = 100,
nAMT = 101,
nREQ = 102,
nBAN = 103,
mCN4 = 104,
mCN5 = 105,
mCN6 = 106,
mCN7 = 107,
mNCR = 108,
nPRO = 109,
nVTE = 110,
mAGL = 111,
mRGL = 112,
bVTR = 128,
bMUT = 129,
bCIH = 130,
bCIL = 131,
bBAN = 132,
bBAS = 133,
bBSF = 134,
bHVE = 135,
bUSR = 136,
bMD2 = 137,
bMD3 = 138,
bADD = 139,
bADU = 140,
bMD6 = 141,
bMD7 = 142,
bBTP = 143,
bLAT = 144,
nLST = 145,
nFIN = 146,
nLPP = 147,
nDC0 = 148,
nDC1 = 149,
nCSR = 150,
nRES = 151,
WirelessBondUpdate = 256,
bBTS = 152,
bNJM = 153,
AuxInState = 257,
TxAddFail = 258,
OutgoingGet = 259,
IncomingGet = 260,
OutgoingSet = 261,
TxAddSuccess = 262,
TxDelete = 263,
VolUp = 264,
VolDown = 265,
SaveGLP = 266,
BondState = 267,
PowerConserve = 268,
UpdateGLP = 269,
ForcePowerDown = 270,
Varactor = 271,
BootNotify = 272,
NadjaDACProgrammingComplete = 273,
NadjaProjectDefinedData = 274,
NadjaShutdown = 275,
StandbyButtonActivity = 276,
NadjaTxSilenceThreshold = 277,
BTVolume = 278,
ForceGreenlistPointMode = 279,
NadjaDest = 280,
RxChannelMapUpdate = 281,
NadjaBlackListData = 282,
NadjaDebug = 283
};

static const std::uint16_t kMaxDataLength = 0x8;
static const std::uint16_t kGreenListLen = 0xa;
static const std::uint16_t kRxNameLen = 0x8;
static const std::uint16_t kBaseUnitBits = 0x10;
static const std::uint16_t kInvalidHandle = 0xff;
static const std::uint16_t kPackedDataSizeInWords = 0x4;

template <RegIndex reg>
static inline constexpr std::size_t GetRegLen(void)
{
  return
    reg == RegIndex::hCMD ? 1 :
    reg == RegIndex::hPLS ? 1 :
    reg == RegIndex::hVOL ? 2 :
    reg == RegIndex::hEQS ? 1 :
    reg == RegIndex::hTRP ? 2 :
    reg == RegIndex::hBAT ? 1 :
    reg == RegIndex::hDAT ? 6 :
    reg == RegIndex::hTTM ? 2 :
    reg == RegIndex::hSSL ? 1 :
    reg == RegIndex::gAUP ? 1 :
    reg == RegIndex::gCFG ? 1 :
    reg == RegIndex::gRMP ? 2 :
    reg == RegIndex::gIRQ ? 8 :
    reg == RegIndex::gIRE ? 1 :
    reg == RegIndex::gTXM ? 1 :
    reg == RegIndex::gTHI ? 8 :
    reg == RegIndex::gTHV ? 1 :
    reg == RegIndex::gTSV ? 8 :
    reg == RegIndex::gTN0 ? 8 :
    reg == RegIndex::gTN1 ? 8 :
    reg == RegIndex::gTN2 ? 8 :
    reg == RegIndex::gTN3 ? 8 :
    reg == RegIndex::hMD0 ? 8 :
    reg == RegIndex::hMD1 ? 8 :
    reg == RegIndex::hMD2 ? 8 :
    reg == RegIndex::hMD3 ? 8 :
    reg == RegIndex::hMD4 ? 8 :
    reg == RegIndex::hMD5 ? 8 :
    reg == RegIndex::hMD6 ? 8 :
    reg == RegIndex::hMD7 ? 8 :
    reg == RegIndex::gFBD ? 1 :
    reg == RegIndex::hREQ ? 2 :
    reg == RegIndex::hREA ? 1 :
    reg == RegIndex::hSYN ? 1 :
    reg == RegIndex::gMOD ? 8 :
    reg == RegIndex::gPWR ? 1 :
    reg == RegIndex::gVOF ? 1 :
    reg == RegIndex::hMUT ? 1 :
    reg == RegIndex::gTN4 ? 8 :
    reg == RegIndex::gTN5 ? 8 :
    reg == RegIndex::gTN6 ? 8 :
    reg == RegIndex::gTN7 ? 8 :
    reg == RegIndex::gDLY ? 2 :
    reg == RegIndex::hUSR ? 8 :
    reg == RegIndex::gLST ? 1 :
    reg == RegIndex::gFIN ? 0 :
    reg == RegIndex::gLPP ? 2 :
    reg == RegIndex::gDC0 ? 8 :
    reg == RegIndex::gDC1 ? 8 :
    reg == RegIndex::gCSR ? 3 :
    reg == RegIndex::gRES ? 1 :
    reg == RegIndex::gDIF ? 1 :
    reg == RegIndex::gRSI ? 1 :
    reg == RegIndex::mGLP ? 1 :
    reg == RegIndex::mGLS ? 1 :
    reg == RegIndex::mGT0 ? 8 :
    reg == RegIndex::mGT1 ? 8 :
    reg == RegIndex::mGT2 ? 8 :
    reg == RegIndex::mGT3 ? 8 :
    reg == RegIndex::mGT4 ? 8 :
    reg == RegIndex::mGT5 ? 8 :
    reg == RegIndex::mGT6 ? 8 :
    reg == RegIndex::mGT7 ? 8 :
    reg == RegIndex::mGT8 ? 8 :
    reg == RegIndex::mGT9 ? 8 :
    reg == RegIndex::mSKB ? 1 :
    reg == RegIndex::mCMD ? 0 :
    reg == RegIndex::mCN0 ? 8 :
    reg == RegIndex::mCN1 ? 8 :
    reg == RegIndex::mCN2 ? 8 :
    reg == RegIndex::mCN3 ? 8 :
    reg == RegIndex::nVOL ? 3 :
    reg == RegIndex::nVTR ? 1 :
    reg == RegIndex::nRAU ? 1 :
    reg == RegIndex::nRAL ? 1 :
    reg == RegIndex::nRHI ? 8 :
    reg == RegIndex::nRXD ? 1 :
    reg == RegIndex::nPDS ? 1 :
    reg == RegIndex::nSKU ? 4 :
    reg == RegIndex::nIRQ ? 8 :
    reg == RegIndex::nIRE ? 1 :
    reg == RegIndex::nSTE ? 1 :
    reg == RegIndex::nRHV ? 1 :
    reg == RegIndex::nRSV ? 8 :
    reg == RegIndex::nPST ? 1 :
    reg == RegIndex::nRN0 ? 8 :
    reg == RegIndex::nRN1 ? 8 :
    reg == RegIndex::nRN2 ? 8 :
    reg == RegIndex::nRN3 ? 8 :
    reg == RegIndex::nAVL ? 1 :
    reg == RegIndex::nAMT ? 1 :
    reg == RegIndex::nREQ ? 1 :
    reg == RegIndex::nBAN ? 1 :
    reg == RegIndex::mCN4 ? 8 :
    reg == RegIndex::mCN5 ? 8 :
    reg == RegIndex::mCN6 ? 8 :
    reg == RegIndex::mCN7 ? 8 :
    reg == RegIndex::mNCR ? 1 :
    reg == RegIndex::nPRO ? 8 :
    reg == RegIndex::nVTE ? 1 :
    reg == RegIndex::mAGL ? 8 :
    reg == RegIndex::mRGL ? 8 :
    reg == RegIndex::bVTR ? 1 :
    reg == RegIndex::bMUT ? 1 :
    reg == RegIndex::bCIH ? 5 :
    reg == RegIndex::bCIL ? 5 :
    reg == RegIndex::bBAN ? 1 :
    reg == RegIndex::bBAS ? 4 :
    reg == RegIndex::bBSF ? 3 :
    reg == RegIndex::bHVE ? 1 :
    reg == RegIndex::bUSR ? 8 :
    reg == RegIndex::bMD2 ? 8 :
    reg == RegIndex::bMD3 ? 8 :
    reg == RegIndex::bADD ? 8 :
    reg == RegIndex::bADU ? 8 :
    reg == RegIndex::bMD6 ? 8 :
    reg == RegIndex::bMD7 ? 8 :
    reg == RegIndex::bBTP ? 1 :
    reg == RegIndex::bLAT ? 1 :
    reg == RegIndex::nLST ? 1 :
    reg == RegIndex::nFIN ? 0 :
    reg == RegIndex::nLPP ? 2 :
    reg == RegIndex::nDC0 ? 8 :
    reg == RegIndex::nDC1 ? 8 :
    reg == RegIndex::nCSR ? 3 :
    reg == RegIndex::nRES ? 1 :
    reg == RegIndex::WirelessBondUpdate ? 1 :
    reg == RegIndex::bBTS ? 1 :
    reg == RegIndex::bNJM ? 1 :
    reg == RegIndex::AuxInState ? 1 :
    reg == RegIndex::TxAddFail ? 0 :
    reg == RegIndex::OutgoingGet ? 8 :
    reg == RegIndex::IncomingGet ? 8 :
    reg == RegIndex::OutgoingSet ? 1 :
    reg == RegIndex::TxAddSuccess ? 0 :
    reg == RegIndex::TxDelete ? 0 :
    reg == RegIndex::VolUp ? 0 :
    reg == RegIndex::VolDown ? 0 :
    reg == RegIndex::SaveGLP ? 0 :
    reg == RegIndex::BondState ? 1 :
    reg == RegIndex::PowerConserve ? 1 :
    reg == RegIndex::UpdateGLP ? 0 :
    reg == RegIndex::ForcePowerDown ? 1 :
    reg == RegIndex::Varactor ? 2 :
    reg == RegIndex::BootNotify ? 0 :
    reg == RegIndex::NadjaDACProgrammingComplete ? 0 :
    reg == RegIndex::NadjaProjectDefinedData ? 8 :
    reg == RegIndex::NadjaShutdown ? 0 :
    reg == RegIndex::StandbyButtonActivity ? 0 :
    reg == RegIndex::NadjaTxSilenceThreshold ? 1 :
    reg == RegIndex::BTVolume ? 1 :
    reg == RegIndex::ForceGreenlistPointMode ? 0 :
    reg == RegIndex::NadjaDest ? 1 :
    reg == RegIndex::RxChannelMapUpdate ? 1 :
    reg == RegIndex::NadjaBlackListData ? 8 :
    reg == RegIndex::NadjaDebug ? 8 :
    0;
}

// API types that are simply an API index and a pointer into the reg array
using api_t_i = generic_api_t<RegIndex, std::uint16_t>;
using api_t = OriginTagger<api_t_i>;

using api_loaded_t_i = generic_api_loaded_t<RegIndex, std::uint16_t, kMaxDataLength>;
using api_loaded_t = OriginTagger<api_loaded_t_i>;
using api_loaded_tagged_t = DestinationTagger<api_loaded_t_i>;

using api_packed_t_i = generic_api_packed_t<RegIndex, kPackedDataSizeInWords>;
using api_packed_t = OriginTagger<api_packed_t_i>;
using api_packed_tagged_t = DestinationTagger<api_packed_t_i>;

using api_data_t = api_packed_t::PackedDataTy;
using api_unpacked_data_t = api_packed_t::UnpackedDataTy;

#endif //SKAA_COMMON_API_CONSTS_H
