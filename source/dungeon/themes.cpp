/**
 * @file themes.cpp
 *
 * Implementation of the theme room placing algorithms.
 */
#include "all.h"

#include <QApplication>
#include <QElapsedTimer>
#include "../progressdialog.h"

int numthemes;
static bool _gbShrineFlag;
static bool _gbSkelRoomFlag;
static bool _gbGoatFlag;
static bool _gbWeaponFlag;
static bool _gbArmorFlag;
static bool _gbTreasureFlag;
static bool _gbCauldronFlag;
static bool _gbMFountainFlag;
static bool _gbTFountainFlag;
static bool _gbPFountainFlag;
static bool _gbBFountainFlag;
int zharlib;
ThemeStruct themes[MAXTHEMES];
static int currThemeId;
//#define THEMEQUERY 1
/** Specifies the set of special theme IDs from which one will be selected at random. */
static const int ThemeGood[4] = { THEME_GOATSHRINE, THEME_SHRINE, THEME_SKELROOM, THEME_LIBRARY };
/** Specifies a 5x5 area to fit theme objects. */
static const int trm5x[] = {
	0, 0, 0, 0, 0,
	-1, -1, -1, -1, -1,
	-2, -2, -2, -2, -2,
	1, 1, 1, 1, 1,
	2, 2, 2, 2, 2
};
/** Specifies a 5x5 area to fit theme objects. */
static const int trm5y[] = {
	-2, -1, 0, 1, 2,
	-2, -1, 0, 1, 2,
	-2, -1, 0, 1, 2,
	-2, -1, 0, 1, 2,
	-2, -1, 0, 1, 2
};
/** Specifies a 3x3 area to fit theme objects. */
static const int trm3x[] = {
	0, 0, 0,
	-1, -1, -1,
	1, 1, 1
};
/** Specifies a 3x3 area to fit theme objects. */
static const int trm3y[] = {
	-1, 0, 1,
	-1, 0, 1,
	-1, 0, 1
};

static void QueryTheme(int themeId, void (func)(int x, int y, void *param), void *userParam)
{
	int xx, yy;
	const ThemeStruct &theme = themes[themeId];
	// BYTE tv = theme._tsTransVal;

	for (xx = theme._tsx1; xx < theme._tsx2; xx++) {
		for (yy = theme._tsy1; yy < theme._tsy2; yy++) {
			// if (dTransVal[xx][yy] == tv)
				func(xx, yy, userParam);
		}
	}
}

static int TFit_Shrine(int themeId)
{
	int xx, yy, numMatches;
	const ThemeStruct &theme = themes[themeId];
	BYTE tv = theme._tsTransVal;

	numMatches = 0;
	yy = theme._tsy1;
	for (xx = theme._tsx1 + 1; xx < theme._tsx2 - 1; xx++) {
		if (/*dTransVal[xx][yy] == tv &&*/ !nSolidTable[dPiece[xx][yy]]) {
            // dProgress() << QString("TFit_Shrine check 0 non solid %1:%2 pnn%3 trap%4 solid%5:%6:%7:%8.").arg(xx).arg(yy).arg(dPiece[xx][yy - 1]).arg(nSpecTrapTable[dPiece[xx][yy - 1]] & PST_TRAP_TYPE)
            //    .arg(nSolidTable[dPiece[xx - 1][yy]]).arg(nSolidTable[dPiece[xx + 1][yy]]).arg(nSolidTable[dPiece[xx - 1][yy - 1]]).arg(nSolidTable[dPiece[xx + 1][yy - 1]]);
			if ((nSpecTrapTable[dPiece[xx][yy - 1]] & PST_TRAP_TYPE) == PST_RIGHT
			 // make sure the place is wide enough
			 // - on the inside
			 && !nSolidTable[dPiece[xx - 1][yy]]
			 && !nSolidTable[dPiece[xx + 1][yy]]
			 // - on the wall (to avoid doors)
			 && nSolidTable[dPiece[xx - 1][yy - 1]]
			 && nSolidTable[dPiece[xx + 1][yy - 1]]
			 // make sure it is in the same room
			 /*&& dTransVal[xx - 1][yy] == tv
			 && dTransVal[xx + 1][yy] == tv*/) {
				// assert(dObject[xx][yy] == 0);
				// assert(dObject[xx - 1][yy] == 0);
				// assert(dObject[xx + 1][yy] == 0);
                /*if (nSolidTable[dPiece[xx - 1][yy]])
                    dProgressErr() << QString("TFit_Shrine failed(0) to check internal solid piece at %1:%2. Room: %3:%4;%5:%6.").arg(xx - 1).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
                if (nSolidTable[dPiece[xx + 1][yy]])
                    dProgressErr() << QString("TFit_Shrine failed(1) to check internal solid piece at %1:%2. Room: %3:%4;%5:%6.").arg(xx + 1).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);*/

                if (dTransVal[xx - 1][yy] != tv)
                    dProgressErr() << QString("TFit_Shrine failed(0) to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx - 1).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
                if (dTransVal[xx + 1][yy] != tv)
                    dProgressErr() << QString("TFit_Shrine failed(1) to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx + 1).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
				drlg.thLocs[numMatches].tpdx = xx;
				drlg.thLocs[numMatches].tpdy = yy;
				drlg.thLocs[numMatches].tpdvar1 = 1;
				drlg.thLocs[numMatches].tpdvar2 = 0;
				numMatches++;
				static_assert(lengthof(drlg.thLocs) >= (10 - 2 - (1 + 1)) * (10 - 2 - (1 + 1)), "TFit_Shrine skips limit checks assuming enough thLocs entries I.");
				// if (numMatches == lengthof(drlg.thLocs))
				//	goto done;
			}
		} else {
            // dProgressErr() << QString("TFit_Shrine failed(0) to check solid piece at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
		}
	}
	xx = theme._tsx1;
	for (yy = theme._tsy1 + 1; yy < theme._tsy2 - 1; yy++) {
		if (/*dTransVal[xx][yy] == tv &&*/ !nSolidTable[dPiece[xx][yy]]) {
        // dProgress() << QString("TFit_Shrine check 1 non solid %1:%2 pnn%3 trap%4 solid%5:%6:%7:%8.").arg(xx).arg(yy).arg(dPiece[xx - 1][yy]).arg(nSpecTrapTable[dPiece[xx - 1][yy]] & PST_TRAP_TYPE)
        //    .arg(nSolidTable[dPiece[xx][yy - 1]]).arg(nSolidTable[dPiece[xx][yy + 1]]).arg(nSolidTable[dPiece[xx - 1][yy - 1]]).arg(nSolidTable[dPiece[xx - 1][yy + 1]]);
			if ((nSpecTrapTable[dPiece[xx - 1][yy]] & PST_TRAP_TYPE) == PST_LEFT
			 // make sure the place is wide enough
			 // - on the inside
			 && !nSolidTable[dPiece[xx][yy - 1]]
			 && !nSolidTable[dPiece[xx][yy + 1]]
			 // - on the wall (to avoid doors)
			 && nSolidTable[dPiece[xx - 1][yy - 1]]
			 && nSolidTable[dPiece[xx - 1][yy + 1]]
			 // make sure it is in the same room
			 /*&& dTransVal[xx][yy - 1] == tv
			 && dTransVal[xx][yy + 1] == tv*/) {
				// assert(dObject[xx][yy] == 0);
				// assert(dObject[xx][yy - 1] == 0);
				// assert(dObject[xx][yy + 1] == 0);
                /*if (nSolidTable[dPiece[xx][yy - 1]])
                    dProgressErr() << QString("TFit_Shrine failed(2) to check internal solid piece at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy - 1).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
                if (nSolidTable[dPiece[xx][yy + 1]])
                    dProgressErr() << QString("TFit_Shrine failed(3) to check internal solid piece at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy + 1).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);*/

                if (dTransVal[xx][yy - 1] != tv)
                    dProgressErr() << QString("TFit_Shrine failed(2) to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy - 1).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
                if (dTransVal[xx][yy + 1] != tv)
                    dProgressErr() << QString("TFit_Shrine failed(3) to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy + 1).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
				drlg.thLocs[numMatches].tpdx = xx;
				drlg.thLocs[numMatches].tpdy = yy;
				drlg.thLocs[numMatches].tpdvar1 = 0;
				drlg.thLocs[numMatches].tpdvar2 = 0;
				numMatches++;
				static_assert(lengthof(drlg.thLocs) >= (10 - 2 - (1 + 1)) * (10 - 2 - (1 + 1)), "TFit_Shrine skips limit checks assuming enough thLocs entries II.");
				// if (numMatches == lengthof(drlg.thLocs))
				//	goto done;
			}
		} else {
            // dProgressErr() << QString("TFit_Shrine failed(1) to check solid piece at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
		}
	}
// done:
    // dProgress() << QString("TFit_Shrine check matches %1. ").arg(numMatches);
	if (numMatches == 0)
		return -1;
	static_assert(lengthof(drlg.thLocs) < 0x7FFF, "TFit_Shrine uses random_low to select a matching location.");
	return random_low(0, numMatches);
}

static int TFit_Obj5(int themeId)
{
	int xx, yy, i, numMatches;
	const ThemeStruct &theme = themes[themeId];
	BYTE tv = theme._tsTransVal;

	numMatches = 0;
	for (xx = theme._tsx1 + 2; xx < theme._tsx2 - 2; xx++) {
		for (yy = theme._tsy1 + 2; yy < theme._tsy2 - 2; yy++) {
			if (/*dTransVal[xx][yy] == tv &&*/ !nSolidTable[dPiece[xx][yy]]) {
				static_assert(lengthof(trm5x) == lengthof(trm5y), "Mismatching trm5 tables.");
				for (i = 0; i < lengthof(trm5x); i++) {
					if (nSolidTable[dPiece[xx + trm5x[i]][yy + trm5y[i]]]) {
						break;
					}
					if (dTransVal[xx + trm5x[i]][yy + trm5y[i]] != tv) {
                        dProgressErr() << QString("TFit_Obj5 failed to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx + trm5x[i]).arg(yy + trm5y[i]).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
						// break;
					}
				}
				if (i == lengthof(trm5x)) {
					drlg.thLocs[numMatches].tpdx = xx;
					drlg.thLocs[numMatches].tpdy = yy;
					drlg.thLocs[numMatches].tpdvar1 = 0;
					drlg.thLocs[numMatches].tpdvar2 = 0;
					numMatches++;
					static_assert(lengthof(drlg.thLocs) >= (10 - 2 - (3 + 3)) * (10 - 2 - (3 + 3)), "TFit_Obj5 skips limit checks assuming enough thLocs entries II.");
					// if (numMatches == lengthof(drlg.thLocs))
					//	goto done;
				}
			}
		}
	}
// done:
	if (numMatches == 0)
		return -1;
	static_assert(lengthof(drlg.thLocs) < 0x7FFF, "TFit_Obj5 uses random_low to select a matching location.");
	return random_low(0, numMatches);
}

static bool CheckThemeObj3(int x, int y)
{
	int i, xx, yy;
    const int themeId = currThemeId;
	const ThemeStruct &theme = themes[themeId];
	BYTE tv = theme._tsTransVal;

	static_assert(lengthof(trm3x) == lengthof(trm3y), "Mismatching trm3 tables.");
	for (i = 0; i < lengthof(trm3x); i++) {
		xx = x + trm3x[i];
		yy = y + trm3y[i];
		//if (xx < 0 || yy < 0)
		//	return false;
		if (dTransVal[xx][yy] != tv)
            dProgressErr() << QString("CheckThemeObj3 failed to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
			//return false;
		if ((nSolidTable[dPiece[xx][yy]] | dObject[xx][yy]) != 0)
			return false;
	}

	return true;
}

static int TFit_Obj3(int themeId)
{
	int xx, yy, numMatches;
	const ThemeStruct &theme = themes[themeId];

	numMatches = 0;
	for (xx = theme._tsx1 + 1; xx < theme._tsx2 - 1; xx++) {
		for (yy = theme._tsy1 + 1; yy < theme._tsy2 - 1; yy++) {
			if (CheckThemeObj3(xx, yy)) {
				drlg.thLocs[numMatches].tpdx = xx;
				drlg.thLocs[numMatches].tpdy = yy;
				drlg.thLocs[numMatches].tpdvar1 = 0;
				drlg.thLocs[numMatches].tpdvar2 = 0;
				numMatches++;
				static_assert(lengthof(drlg.thLocs) >= (10 - 2 - (2 + 2)) * (10 - 2 - (2 + 2)), "TFit_Obj3 skips limit checks assuming enough thLocs entries II.");
				// if (numMatches == lengthof(drlg.thLocs))
				//	goto done;
			}
		}
	}
// done:
	if (numMatches == 0)
		return -1;
	static_assert(lengthof(drlg.thLocs) < 0x7FFF, "TFit_Obj3 uses random_low to select a matching location.");
	return random_low(0, numMatches);
}

static bool SpecialThemeFit(int themeId, int themeType)
{
	bool rv;
	BYTE req;
	int loc;

	switch (themeType) {
	case THEME_BARREL:
	case THEME_MONSTPIT:
		rv = true;
		req = 0;
		break;
	case THEME_SHRINE:
	case THEME_LIBRARY:
		rv = _gbShrineFlag;
		req = 1;
		break;
	case THEME_SKELROOM:
		rv = _gbSkelRoomFlag;
		req = 3;
		break;
	case THEME_BLOODFOUNTAIN:
		rv = _gbBFountainFlag;
		req = 3;
		_gbBFountainFlag = false;
		break;
	case THEME_PURIFYINGFOUNTAIN:
		rv = _gbPFountainFlag;
		req = 3;
		_gbPFountainFlag = false;
		break;
	case THEME_MURKYFOUNTAIN:
		rv = _gbMFountainFlag;
		req = 3;
		_gbMFountainFlag = false;
		break;
	case THEME_TEARFOUNTAIN:
		rv = _gbTFountainFlag;
		req = 3;
		_gbTFountainFlag = false;
		break;
	case THEME_CAULDRON:
		rv = _gbCauldronFlag;
		req = 3;
		_gbCauldronFlag = false;
		break;
	case THEME_GOATSHRINE:
		rv = _gbGoatFlag;
		req = 3;
		break;
	case THEME_WEAPONRACK:
		rv = _gbWeaponFlag;
		req = 2;
		break;
	case THEME_ARMORSTAND:
		rv = _gbArmorFlag;
		req = 2;
		break;
	case THEME_TORTURE:
	case THEME_DECAPITATED:
	case THEME_BRNCROSS:
		rv = true;
		req = 2;
		break;
	case THEME_TREASURE:
		rv = _gbTreasureFlag;
		req = 0;
		_gbTreasureFlag = false;
		break;
	default:
		ASSUME_UNREACHABLE
		rv = false;
		req = 0;
		break;
	}
	loc = -1;
	if (rv) {
		switch (req) {
		case 0:
			loc = 0;
			break;
		case 1:
			loc = TFit_Shrine(themeId);
			break;
		case 2:
			loc = TFit_Obj3(themeId);
			break;
		case 3:
			loc = TFit_Obj5(themeId);
			break;
		default:
			ASSUME_UNREACHABLE
		}
	}
	if (loc < 0)
		return false;
	themes[themeId]._tsType = themeType;
	themes[themeId]._tsObjX = drlg.thLocs[loc].tpdx;
	themes[themeId]._tsObjY = drlg.thLocs[loc].tpdy;
	themes[themeId]._tsObjVar1 = drlg.thLocs[loc].tpdvar1;
	// themes[themeId]._tsObjVar2 = drlg.thLocs[loc].tpdvar2;
	return true;
}

void InitLvlThemes()
{
	numthemes = 0;
	zharlib = -1;
}

void InitThemes()
{
	int sh, i, j, x, y, x1, y1, x2, y2;

	// assert(currLvl._dType != DTYPE_TOWN);
	if (numthemes == 0)
		return;
	// assert(currLvl._dLevelNum < DLV_HELL4 || (currLvl._dDynLvl && currLvl._dLevelNum == DLV_HELL4)); // there are no themes in hellfire (and on diablo-level)
	static_assert(DBORDERX == DBORDERY, "Shift of InitThemes requires matching borders.");
	sh = DBORDERX + (currLvl._dDunType == DGT_CAVES ? 1 : 0); // shift location of the room where the walls are on the southern side of the tile (fences in caves)
	// for (i = 0; i < numthemes; i++) {
	for (i = numthemes - 1; i >= 0; i--) {
		x1 = themes[i]._tsx1;
		y1 = themes[i]._tsy1;
		x2 = themes[i]._tsx2;
		y2 = themes[i]._tsy2;
		// convert to subtile-coordinates and select the internal subtiles of the room [p0;p1)
		x1 = 2 * x1 + 1 + sh;
		y1 = 2 * y1 + 1 + sh;
		x2 = 2 * x2 + sh;
		y2 = 2 * y2 + sh;
		themes[i]._tsx1 = x1;
		themes[i]._tsy1 = y1;
		themes[i]._tsx2 = x2;
		themes[i]._tsy2 = y2;
		// select transval
		themes[i]._tsTransVal = dTransVal[x1 + 1][y1 + 1];
        if (themes[i]._tsTransVal == 0) {
            dProgressErr() << QApplication::tr("Invalid theme room @%1:%2 .. %3:%4.").arg(themes[i]._tsx1).arg(themes[i]._tsy1).arg(themes[i]._tsx2).arg(themes[i]._tsy2);
        // } else {
        //    dProgress() << QString("Themeroom %1: %2:%3;%4:%5 tv%6.").arg(i).arg(themes[i]._tsx1).arg(themes[i]._tsy1).arg(themes[i]._tsx2).arg(themes[i]._tsy2).arg(themes[i]._tsTransVal);
        }
		// protect themes with dFlags - TODO: extend the protection +1 to prevent overdrawn shrine and torch? unlikely + protection would prevent torches in theme rooms...
		// v = themes[i]._tsTransVal;
		for (x = x1; x < x2; x++) {
			for (y = y1; y < y2; y++) {
				// if (dTransVal[x][y] == v) { -- wall?
					dFlags[x][y] |= BFLAG_MON_PROTECT | BFLAG_OBJ_PROTECT;
				// }
			}
		}
	}

	// select theme types
	// TODO: use dType instead
	_gbShrineFlag = currLvl._dDunType != DGT_CAVES && currLvl._dDunType != DGT_HELL;
	_gbSkelRoomFlag = _gbShrineFlag && numSkelTypes != 0;
	_gbGoatFlag = numGoatTypes != 0;
	_gbWeaponFlag = currLvl._dDunType != DGT_CATHEDRAL;
	_gbArmorFlag = currLvl._dDunType != DGT_CATHEDRAL;
	_gbCauldronFlag = currLvl._dDunType == DGT_HELL;
	_gbBFountainFlag = true;
	_gbMFountainFlag = true;
	_gbPFountainFlag = true;
	_gbTFountainFlag = true;
	_gbTreasureFlag = true;

	if (QuestStatus(Q_ZHAR)) {
		for (i = 0; i < numthemes; i++) {
            currThemeId = i;
			if (SpecialThemeFit(i, THEME_LIBRARY)) {
				zharlib = i;
				break;
			}
		}
	}
	for (i = 0; i < numthemes; i++) {
        currThemeId = i;
		if (i != zharlib) {
			j = ThemeGood[random_(0, lengthof(ThemeGood))];
			while (!SpecialThemeFit(i, j))
				j = random_(0, NUM_THEMES);
		}
	}
}

/*
 * Place a theme object with the specified frequency.
 * @param theme: the theme in which the object should be placed
 * @param type: the type of the object to place
 * @param rndfrq: the frequency to place the object
 */
typedef struct PlaceObj3QueryParam {
	int rndfrq;
	int type;
} PlaceObj3QueryParam;
static void Place_Obj3_Query(int xx, int yy, void* userParam)
{
	PlaceObj3QueryParam* param = (PlaceObj3QueryParam*)userParam;
	if (CheckThemeObj3(xx, yy) && random_low(0, param->rndfrq) == 0) {
		AddObject(param->type, xx, yy);
	}
}
static void Place_Obj3(const ThemeStruct &theme, int type, int rndfrq)
{
#ifdef THEMEQUERY
	PlaceObj3QueryParam param;
	param.rndfrq = rndfrq;
	param.type = type;
	QueryTheme(currThemeId, Place_Obj3_Query, &param);
#else
	int xx, yy;
	// assert(rndfrq > 0);
	for (xx = theme._tsx1 + 1; xx < theme._tsx2 - 1; xx++) {
		for (yy = theme._tsy1 + 1; yy < theme._tsy2 - 1; yy++) {
			if (CheckThemeObj3(xx, yy) && random_low(0, rndfrq) == 0) {
				AddObject(type, xx, yy);
			}
		}
	}
#endif
}
/**
 * PlaceThemeMonsts places theme monsters with the specified frequency.
 *
 * @param theme: the theme in which the monsters should be placed
 */
typedef struct ThemeMonstsParam {
	int rndfrq;
	int mtype;
} ThemeMonstsParam;
static void Theme_Monsts_Query(int xx, int yy, void* userParam)
{
	ThemeMonstsParam* param = (ThemeMonstsParam*)userParam;
    int themeId = currThemeId;
	const ThemeStruct &theme = themes[themeId];

    if (dTransVal[xx][yy] != theme._tsTransVal) {
        dProgressErr() << QString("Theme_Monsts_Query failed to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
    }
	if (/*dTransVal[xx][yy] == tv &&*/ (nSolidTable[dPiece[xx][yy]] | dObject[xx][yy]) == 0) {
		if (random_low(0, param->rndfrq) == 0) {
			PlaceMonsterAt(param->mtype, xx, yy);
		}
	}
}
static void PlaceThemeMonsts(const ThemeStruct &theme)
{
	int mtidx, xx, yy;
	BYTE rndfrq = 32u * 32u / 2 / AllLevels[currLvl._dLevelNum].dMonDensity;
	if (rndfrq == 0) rndfrq = 1;

	// assert(numScaTypes != 0);
	mtidx = mapScaTypes[random_low(0, numScaTypes)];
#ifdef THEMEQUERY
	ThemeMonstsParam param;
	param.rndfrq = rndfrq;
	param.mtype = mtidx;
	QueryTheme(currThemeId, Theme_Monsts_Query, &param);
#else
	for (xx = theme._tsx1; xx < theme._tsx2; xx++) {
		for (yy = theme._tsy1; yy < theme._tsy2; yy++) {
            if (dTransVal[xx][yy] != theme._tsTransVal) {
                dProgressErr() << QString("PlaceThemeMonsts failed to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
            }
			if (/*dTransVal[xx][yy] == tv &&*/ (nSolidTable[dPiece[xx][yy]] | dObject[xx][yy]) == 0) {
				if (random_low(0, rndfrq) == 0) {
					PlaceMonsterAt(mtidx, xx, yy);
				}
			}
		}
	}
#endif
}

/**
 * Theme_Barrel initializes the barrel theme.
 *
 * @param themeId: theme id.
 */
typedef struct ThemeBarrelParam {
	int barrnd;
} ThemeBarrelParam;
static void Theme_Barrel_Query(int xx, int yy, void* userParam)
{
	ThemeBarrelParam* param = (ThemeBarrelParam*)userParam;
    int themeId = currThemeId;
	const ThemeStruct &theme = themes[themeId];

    if (dTransVal[xx][yy] != theme._tsTransVal) {
        dProgressErr() << QString("Theme_Barrel_Query failed to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
    }
	if (/*dTransVal[xx][yy] == tv &&*/ !nSolidTable[dPiece[xx][yy]]) {
		if (random_low(0, param->barrnd) == 0) {
			int r = random_low(0, param->barrnd) == 0 ? OBJ_BARREL : OBJ_BARRELEX;
			AddObject(r, xx, yy);
		}
	}
}
static void Theme_Barrel(int themeId)
{
	int r, xx, yy;
	const BYTE barrnds[4] = { 2, 6, 4, 8 };
	const BYTE barrnd = barrnds[currLvl._dDunType - 1];     // TODO: use dType instead?
	const ThemeStruct &theme = themes[themeId];

#ifdef THEMEQUERY
	ThemeBarrelParam param;
	param.barrnd = barrnd;
	QueryTheme(themeId, Theme_Barrel_Query, &param);
#else
	for (xx = theme._tsx1; xx < theme._tsx2; xx++) {
		for (yy = theme._tsy1; yy < theme._tsy2; yy++) {
            if (dTransVal[xx][yy] != theme._tsTransVal) {
                dProgressErr() << QString("Theme_Barrel failed to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
            }
			if (/*dTransVal[xx][yy] == tv &&*/ !nSolidTable[dPiece[xx][yy]]) {
				if (random_low(0, barrnd) == 0) {
					r = random_low(0, barrnd) == 0 ? OBJ_BARREL : OBJ_BARRELEX;
					AddObject(r, xx, yy);
				}
			}
		}
	}
#endif
	PlaceThemeMonsts(theme);
}

/**
 * Theme_Shrine initializes the shrine theme.
 *
 * @param themeId: theme id.
 */
static void Theme_Shrine(int themeId)
{
	int xx, yy;
	const ThemeStruct &theme = themes[themeId];

	xx = theme._tsObjX;
	yy = theme._tsObjY;
	if (theme._tsObjVar1 != 0) {
		AddObject(OBJ_CANDLE2, xx - 1, yy);
		AddObject(OBJ_SHRINER, xx, yy);
		AddObject(OBJ_CANDLE2, xx + 1, yy);
	} else {
		AddObject(OBJ_CANDLE2, xx, yy - 1);
		AddObject(OBJ_SHRINEL, xx, yy);
		AddObject(OBJ_CANDLE2, xx, yy + 1);
	}
	PlaceThemeMonsts(theme);
}

/**
 * Theme_MonstPit initializes the monster pit theme.
 *
 * @param themeId: theme id.
 */
typedef struct ThemeMonstPitParam {
	int r;
} ThemeMonstPitParam;
static void Theme_MonstPit_Query(int xx, int yy, void* userParam)
{
	ThemeMonstPitParam* param = (ThemeMonstPitParam*)userParam;
    int themeId = currThemeId;
	const ThemeStruct &theme = themes[themeId];
    if (dTransVal[xx][yy] != theme._tsTransVal) {
        dProgressErr() << QString("Theme_MonstPit_Query failed to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
    }
	if (/*dTransVal[xx][yy] == tv &&*/ !nSolidTable[dPiece[xx][yy]] && param->r >= 0 && --param->r < 0) {
		PlaceRndItem(xx, yy, CFDQ_GOOD);
	}
}
static void Theme_MonstPit(int themeId)
{
	int r, xx, yy;
	const ThemeStruct &theme = themes[themeId];

	r = random_(11, (theme._tsx2 - theme._tsx1) * (theme._tsy2 - theme._tsy1));
#ifdef THEMEQUERY
	ThemeMonstPitParam param;
	param.r = r;
restart:
	QueryTheme(themeId, Theme_MonstPit_Query, &param);
	if (param.r >= 0)
		goto restart;
#else
	while (true) {
		for (xx = theme._tsx1; xx < theme._tsx2; xx++) {
			for (yy = theme._tsy1; yy < theme._tsy2; yy++) {
                if (dTransVal[xx][yy] != theme._tsTransVal) {
                    dProgressErr() << QString("Theme_MonstPit failed to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
                }
				if (/*dTransVal[xx][yy] == tv &&*/ !nSolidTable[dPiece[xx][yy]] && --r < 0) {
					PlaceRndItem(xx, yy, CFDQ_GOOD);
					goto done;
				}
			}
		}
	}
done:
#endif

	PlaceThemeMonsts(theme);
}

static unsigned ThemeMonCount(const ThemeStruct &theme)
{
	return AllLevels[currLvl._dLevelNum].dMonDensity * (theme._tsx2 - theme._tsx1) * (theme._tsy2 - theme._tsy1);
}

static void AddSkelMonOrBanner(BYTE rnd, int x, int y)
{
	if (!PosOkActor(x, y)) {
		dProgressErr() << QString("AddSkelMonOrBanner failed to place monster to %1:%2 room-id:%3").arg(x).arg(y).arg(dTransVal[x][y]);
		return;
	}
	if (rnd == 0 || random_low(0, rnd) == 0) {
		PlaceMonsterAt(mapSkelTypes[random_low(136, numSkelTypes)], x, y);
	} else {
		AddObject(OBJ_BANNER, x, y);
	}
}

/**
 * Theme_SkelRoom initializes the skeleton room theme.
 *
 * @param themeId: theme id.
 */
static const int8_t SkelPatterns[][2] = {
	{  0,  0 },
	{ -1,  0 },
	{  0, -1 },
	{ -1, -1 },
	{  1, -1 },
	{ -1,  1 },
};
static void Theme_SkelRoom(int themeId)
{
	int xx, yy;
	const ThemeStruct &theme = themes[themeId];
	BYTE monstrnd;
	int8_t objs[2];

	xx = theme._tsObjX;
	yy = theme._tsObjY;

	AddObject(OBJ_SKFIRE, xx, yy);

	monstrnd = 8u * 32u * 32u / ThemeMonCount(theme);
	if (monstrnd == 0) monstrnd = 1;

	AddSkelMonOrBanner(monstrnd, xx - 1, yy - 1);

	AddSkelMonOrBanner(0, xx, yy - 1);

	AddSkelMonOrBanner(monstrnd, xx + 1, yy - 1);

	AddSkelMonOrBanner(monstrnd, xx - 1, yy);

	AddSkelMonOrBanner(monstrnd, xx + 1, yy);

	AddSkelMonOrBanner(monstrnd, xx - 1, yy + 1);

	AddSkelMonOrBanner(0, xx, yy + 1);

	AddSkelMonOrBanner(monstrnd, xx + 1, yy + 1);

	unsigned ver = random_(0, 8);
	if (ver >= (unsigned)lengthof(SkelPatterns)) {
		ver = 0;
	}
	objs[0] = SkelPatterns[ver][0];
	objs[1] = SkelPatterns[ver][1];

	if ((dObject[xx][yy - 3] == 0 || !objects[dObject[xx][yy - 3] - 1]._oDoorFlag)   // not a door
	 && (nSolidTable[dPiece[xx][yy - 3]] || !nSolidTable[dPiece[xx + 1][yy - 3]])) { // or a single path to NE TODO: allow if !nSolidTable[dPiece[xx - 1][yy - 3]]?
		if (dObject[xx][yy - 2] != 0 || dObject[xx][yy - 3] < 0 || (dObject[xx][yy - 3] > 0
             && (currLvl._dType != DTYPE_CATHEDRAL || (objects[dObject[xx][yy - 3] - 1]._otype != OBJ_L1LIGHT && objects[dObject[xx][yy - 3] - 1]._otype != OBJ_TRAPR))
             && (currLvl._dType != DTYPE_CATACOMBS || (objects[dObject[xx][yy - 3] - 1]._otype != OBJ_TRAPR && objects[dObject[xx][yy - 3] - 1]._otype != OBJ_TORCHR1 && objects[dObject[xx][yy - 3] - 1]._otype != OBJ_TORCHM1 && objects[dObject[xx][yy - 3] - 1]._otype != OBJ_BARREL && objects[dObject[xx][yy - 3] - 1]._otype != OBJ_BARRELEX)))) {
//            extern bool stopgen;
//            stopgen = true;
            dProgressErr() << QString("object to north-east %1 type%2 x:%3 y:%4 vs %5").arg(dObject[xx][yy - 3]).arg(objects[dObject[xx][yy - 3]- 1]._otype).arg(xx).arg(theme._tsy1).arg(yy - 3);
        }
		// assert(dObject[xx][yy - 2] == 0);
	} else {
        // if (dObject[xx][yy - 3] == 0 && dObject[xx][yy - 2] == 0 && dPiece[xx][yy - 3] != 11 && dPiece[xx][yy - 3] != 249 && dPiece[xx][yy - 3] != 325 && dPiece[xx + 1][yy - 3] != 270) {
        //if (dObject[xx][yy - 3] == 0 && dObject[xx][yy - 2] == 0 && dPiece[xx][yy - 3] != 553 && dPiece[xx][yy - 3] != 424 /*&& dPiece[xx][yy - 3] != 325 && dPiece[xx + 1][yy - 3] != 270*/) {
        if (dObject[xx][yy - 3] == 0 && dObject[xx][yy - 2] == 0
         && (currLvl._dType != DTYPE_CATHEDRAL || (dPiece[xx][yy - 3] != 11 && dPiece[xx][yy - 3] != 249 && dPiece[xx][yy - 3] != 325 && dPiece[xx + 1][yy - 3] != 270))
         && (currLvl._dType != DTYPE_CATACOMBS || (dPiece[xx][yy - 3] != 553 && dPiece[xx][yy - 3] != 424))) {
//            extern bool stopgen;
//            stopgen = true;
            dProgressErr() << QString("no object to north-east x:%1 y:%2 vs %3 pn%4 type %5").arg(xx).arg(theme._tsy1).arg(yy - 3).arg(dPiece[xx][yy - 3]).arg(automaptype[dPiece[xx][yy - 3]]);
        }
		objs[0] = -1;
	}
	if ((dObject[xx][yy + 3] == 0 || !objects[dObject[xx][yy + 3] - 1]._oDoorFlag)   // not a door
	 && (nSolidTable[dPiece[xx][yy + 3]] || !nSolidTable[dPiece[xx + 1][yy + 3]])) { // or a single path to SW TODO: allow if !nSolidTable[dPiece[xx - 1][yy + 3]]?
        if (dObject[xx][yy + 2] != 0 || dObject[xx][yy + 3] < 0 || (dObject[xx][yy + 3] > 0
             && (currLvl._dType != DTYPE_CATHEDRAL || (objects[dObject[xx][yy + 3] - 1]._otype != OBJ_L1LIGHT && objects[dObject[xx][yy + 3] - 1]._otype != OBJ_TRAPR))
             && (currLvl._dType != DTYPE_CATACOMBS || (objects[dObject[xx][yy + 3] - 1]._otype != OBJ_TRAPR && objects[dObject[xx][yy + 3] - 1]._otype != OBJ_TORCHR1 && objects[dObject[xx][yy + 3] - 1]._otype != OBJ_TORCHM1 && objects[dObject[xx][yy + 3] - 1]._otype != OBJ_BARREL && objects[dObject[xx][yy + 3] - 1]._otype != OBJ_BARRELEX)))) {
//            extern bool stopgen;
//            stopgen = true;
            dProgressErr() << QString("object to south-east %1 type%2 x:%3 y:%4 vs %5").arg(dObject[xx][yy + 3]).arg(objects[dObject[xx][yy + 3] - 1]._otype).arg(xx).arg(theme._tsy2).arg(yy + 3);
        }
		// assert(dObject[xx][yy + 2] == 0);
	} else {
        // if (dObject[xx][yy + 3] == 0 && dObject[xx][yy + 2] == 0 && dPiece[xx][yy + 3] != 11 && dPiece[xx][yy + 3] != 249 && dPiece[xx][yy + 3] != 325 && dPiece[xx + 1][yy + 3] != 270) {
        //if (dObject[xx][yy + 3] == 0 && dObject[xx][yy + 2] == 0 && dPiece[xx][yy + 3] != 553 /*&& dPiece[xx][yy + 3] != 249 && dPiece[xx][yy + 3] != 325 && dPiece[xx + 1][yy + 3] != 270*/) {
        if (dObject[xx][yy + 3] == 0 && dObject[xx][yy + 2] == 0
         && (currLvl._dType != DTYPE_CATHEDRAL || (dPiece[xx][yy + 3] != 11 && dPiece[xx][yy + 3] != 249 && dPiece[xx][yy + 3] != 325 && dPiece[xx + 1][yy + 3] != 270))
         && (currLvl._dType != DTYPE_CATACOMBS || (dPiece[xx][yy + 3] != 553))) {
//            extern bool stopgen;
//            stopgen = true;
            dProgressErr() << QString("no object to south-east x:%1 y:%2 vs %3 pn%4 type %5").arg(xx).arg(theme._tsy2).arg(yy + 3).arg(dPiece[xx][yy + 3]).arg(automaptype[dPiece[xx][yy + 3]]);
        }
		objs[1] = -1;
	}
	if (objs[0] >= 0) {
		AddObject(objs[0] == 0 ? OBJ_BOOK2R : OBJ_BOOK1R, xx, yy - 2);
	}
	if (objs[1] >= 0) {
		AddObject(objs[1] == 0 ? OBJ_BOOK2R : OBJ_BOOK1R, xx, yy + 2);
	}
}

/**
 * Theme_Treasure initializes the treasure theme.
 *
 * @param themeId: theme id.
 */
typedef struct ThemeTreasureParam {
	int treasrnd;
} ThemeTreasureParam;
static void Theme_Treasure_Query(int xx, int yy, void* userParam)
{
	const ThemeTreasureParam* param = (const ThemeTreasureParam*)userParam;
    int themeId = currThemeId;
	const ThemeStruct &theme = themes[themeId];

    if (dTransVal[xx][yy] != theme._tsTransVal) {
        dProgressErr() << QString("Theme_Treasure_Query failed to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
    }
	if (/*dTransVal[xx][yy] == tv &&*/ !nSolidTable[dPiece[xx][yy]]) {
		if (random_low(0, param->treasrnd) == 0) {
			PlaceGoldItem(xx, yy);
		} else if (random_low(0, param->treasrnd) == 0) {
			PlaceRndItem(xx, yy, CFDQ_NORMAL);
		}
	}
}
static void Theme_Treasure(int themeId)
{
	int xx, yy;
	const BYTE treasrnds[4] = { 6, 9, 7, 10 };
	const BYTE treasrnd = treasrnds[currLvl._dDunType - 1]; // TODO: use dType instead?
	const ThemeStruct &theme = themes[themeId];

#ifdef THEMEQUERY
	ThemeTreasureParam param;
	param.treasrnd = treasrnd;
	QueryTheme(themeId, Theme_Treasure_Query, &param);
#else
	for (xx = theme._tsx1; xx < theme._tsx2; xx++) {
		for (yy = theme._tsy1; yy < theme._tsy2; yy++) {
            if (dTransVal[xx][yy] != theme._tsTransVal) {
                dProgressErr() << QString("Theme_Treasure failed to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
            }
			if (/*dTransVal[xx][yy] == tv &&*/ !nSolidTable[dPiece[xx][yy]]) {
				if (random_low(0, treasrnd) == 0) {
					PlaceGoldItem(xx, yy);
				} else if (random_low(0, treasrnd) == 0) {
					PlaceRndItem(xx, yy, CFDQ_NORMAL);
				}
			}
		}
	}
#endif
	PlaceThemeMonsts(theme);
}

/**
 * Theme_Library initializes the library theme.
 *
 * @param themeId: theme id.
 */
#ifdef THEMEQUERY
typedef struct ThemeLibraryParam {
	int librnd;
} ThemeLibraryParam;
static void Theme_Library_Query(int xx, int yy, void* userParam)
{
	const ThemeLibraryParam* param = (const ThemeLibraryParam*)userParam;
	static_assert(OBJ_BOOK2L - 2 == OBJ_BOOK2R, "Theme_Library depends on the order of OBJ_BOOK2L/R");
	type = OBJ_BOOK2L - 2 * random_(0, 2);
	static_assert(OBJ_BOOK2L - 1 == OBJ_BOOK2LN, "Theme_Library depends on the order of OBJ_BOOK2L(N)");
	static_assert(OBJ_BOOK2R - 1 == OBJ_BOOK2RN, "Theme_Library depends on the order of OBJ_BOOK2R(N)");
	if (CheckThemeObj3(xx, yy) && dMonster[xx][yy] == 0 && random_low(0, param->librnd) == 0) {
		AddObject(type - (random_low(0, 2 * librnd) != 0 ? 1 : 0), xx, yy);
	}
}
#endif
static const int8_t LibPatterns[][3] = {
	{ -1, 0, 1 },
	{  1, 0,-1 },
	{  1, 0, 1 },
	{  0, 1, 0 },
};
static int NextLibraryObj(int8_t type, bool notzhar, unsigned ver, int dx)
{
	ver &= 7;
	return type < 0 ? type : (type == 0 ? ((ver & 3) ? OBJ_CANDLE2 : -1) : ((ver == 1 && notzhar) ? -1 : (((!notzhar || ver > 1) ? OBJ_BOOKCASEL : OBJ_BOOKSHELFL) + dx)));
}
static void Theme_Library(int themeId)
{
	int mx ,my, xx, yy, dx, dy, type, t0, t1, t2;
	const BYTE librnds[4] = { 1, 2, 0, 0 };
	BYTE librnd;
	ThemeStruct &theme = themes[themeId];
	const bool placemonsters = /*QuestStatus(Q_ZHAR) &&*/ themeId != zharlib;
	const int8_t* ptrn;

	mx = 0;
	if (!placemonsters && nummonsters < MAXMONSTERS) {
		mx = theme._tsx1 + 3;
		my = theme._tsy1 + 3;
		AddMonsterAt(MT_ZHAR, mx, my);
	}

	xx = theme._tsObjX;
	yy = theme._tsObjY;
	dx = theme._tsObjVar1;
	dy = 1 - dx;
	static_assert(OBJ_BOOKCASEL + 1 == OBJ_BOOKCASER, "Theme_Library depends on the order of OBJ_BOOKCASEL/R");
	static_assert(OBJ_BOOKSHELFL + 1 == OBJ_BOOKSHELFR, "Theme_Library depends on the order of OBJ_BOOKSHELFL/R");
	unsigned ver = random_(0, 1 << (2 + 3 + 3 + 3));
	if (placemonsters
		// make sure the place is wide enough
		// - on the inside
		&& !nSolidTable[dPiece[xx - 2 * dx][yy - 2 * dy]]
		&& !nSolidTable[dPiece[xx + 2 * dx][yy + 2 * dy]]
		 // - on the wall (to avoid doors)
		&& !nSolidTable[dPiece[xx - 2 * dx - dy][yy - 2 * dy - dx]]
		&& !nSolidTable[dPiece[xx - 2 * dx - dy][yy - 2 * dy - dx]]) {
		type = ver & 3;
	} else {
		type = 3;
	}
	ptrn = &LibPatterns[type][0];
	ver >>= 2;
	t0 = NextLibraryObj(ptrn[0], placemonsters, ver, dx);
	ver >>= 3;
	if (t0 >= 0)
		AddObject(t0, xx - dx, yy - dy);
	t1 = NextLibraryObj(ptrn[1], placemonsters, ver, dx);
	ver >>= 3;
	if (t1 >= 0) {
		int oi = AddObject(t1, xx, yy);
		static_assert(MAXOBJECTS < UINT8_MAX, "Theme_Library can not store the object-id of zharlib in the theme-var1");
		if (!placemonsters) // themeId == zharlib
			theme._tsObjVar1 = oi + 1; // ZHAR_SHELF_OI
	}
	t2 = NextLibraryObj(ptrn[2], placemonsters, ver, dx);
	// ver >>= 3;
	if (t2 >= 0)
		AddObject(t2, xx + dx, yy + dy);

	static_assert(DTYPE_CATHEDRAL == 1 && DTYPE_CATACOMBS == 2, "Theme_Library uses dungeon_type as an array-index.");
	// assert(currLvl._dDunType == 1 /* DTYPE_CATHEDRAL */ || currLvl._dDunType == 2 /* DTYPE_CATACOMBS */);
	librnd = librnds[currLvl._dDunType - 1];     // TODO: use dType instead?
#ifdef THEMEQUERY
	ThemeLibraryParam param;
	param.librnd = librnd;
	QueryTheme(themeId, Theme_Library_Query, &param);
#else
	static_assert(OBJ_BOOK2L - 2 == OBJ_BOOK2R, "Theme_Library depends on the order of OBJ_BOOK2L/R");
	type = OBJ_BOOK2L - 2 * random_(0, 2);
	static_assert(OBJ_BOOK2L - 1 == OBJ_BOOK2LN, "Theme_Library depends on the order of OBJ_BOOK2L(N)");
	static_assert(OBJ_BOOK2R - 1 == OBJ_BOOK2RN, "Theme_Library depends on the order of OBJ_BOOK2R(N)");
	for (xx = theme._tsx1 + 1; xx < theme._tsx2 - 1; xx++) {
		for (yy = theme._tsy1 + 1; yy < theme._tsy2 - 1; yy++) {
            if (xx == mx && yy == my) continue;
            if (dMonster[xx][yy] != 0) {
                dProgressErr() << QString("Theme_Library failed to check monsters at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
            }
            if (dObject[xx][yy] != 0) {
                dProgressErr() << QString("Theme_Library failed to check object at %1:%2. Room: %3:%4;%5:%6.").arg(xx).arg(yy).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
            }
			if (CheckThemeObj3(xx, yy) && dMonster[xx][yy] == 0 && random_low(0, librnd) == 0) {
				AddObject(type - (random_low(0, 2 * librnd) != 0 ? 1 : 0), xx, yy);
			}
		}
	}
#endif
	if (placemonsters)
		PlaceThemeMonsts(theme);
}

/**
 * Theme_Torture initializes the torture theme.
 *
 * @param themeId: theme id.
 */
static void Theme_Torture(int themeId)
{
	const BYTE tortrnds[4] = { 6 * 2, 8 * 2, 3 * 2, 8 * 2 };
	const BYTE tortrnd = tortrnds[currLvl._dDunType - 1];   // TODO: use dType instead?
	const ThemeStruct &theme = themes[themeId];

	AddObject(random_(46, 2) ? OBJ_TNUDEW : OBJ_TNUDEM, theme._tsObjX, theme._tsObjY);
	Place_Obj3(theme, OBJ_TNUDEM, tortrnd);
	Place_Obj3(theme, OBJ_TNUDEW, tortrnd);
	PlaceThemeMonsts(theme);
}

/**
 * Theme_BloodFountain initializes the blood fountain theme.
 *
 * @param themeId: theme id.
 */
static void Theme_BloodFountain(int themeId)
{
	const ThemeStruct &theme = themes[themeId];

	AddObject(OBJ_BLOODFTN, theme._tsObjX, theme._tsObjY);
	PlaceThemeMonsts(theme);
}

/**
 * Theme_Decap initializes the decapitated theme.
 *
 * @param themeId: theme id.
 */
static void Theme_Decap(int themeId)
{
	const BYTE decaprnds[4] = { 6, 8, 3, 8 };
	const BYTE decaprnd = decaprnds[currLvl._dDunType - 1]; // TODO: use dType instead?
	const ThemeStruct &theme = themes[themeId];

	AddObject(OBJ_DECAP, theme._tsObjX, theme._tsObjY);
	Place_Obj3(theme, OBJ_DECAP, decaprnd);
	PlaceThemeMonsts(theme);
}

/**
 * Theme_PurifyingFountain initializes the purifying fountain theme.
 *
 * @param themeId: theme id.
 */
static void Theme_PurifyingFountain(int themeId)
{
	const ThemeStruct &theme = themes[themeId];

	AddObject(OBJ_PURIFYINGFTN, theme._tsObjX, theme._tsObjY);
	PlaceThemeMonsts(theme);
}

/**
 * Theme_ArmorStand initializes the armor stand theme.
 *
 * @param themeId: theme id.
 */
static void Theme_ArmorStand(int themeId)
{
	int type;
	const BYTE armorrnds[4] = { 6, 8, 3, 8 };
	const BYTE armorrnd = armorrnds[currLvl._dDunType - 1]; // TODO: use dType instead?
	const ThemeStruct &theme = themes[themeId];

	static_assert(OBJ_ARMORSTANDL - 2 == OBJ_ARMORSTANDR, "Theme_ArmorStand depends on the order of ARMORSTANDL/R");
	type = OBJ_ARMORSTANDL - 2 * random_(0, 2);
	static_assert(OBJ_ARMORSTANDL - 1 == OBJ_ARMORSTANDLN, "Theme_ArmorStand depends on the order of ARMORSTANDL(N)");
	static_assert(OBJ_ARMORSTANDR - 1 == OBJ_ARMORSTANDRN, "Theme_ArmorStand depends on the order of ARMORSTANDR(N)");
	AddObject(type - (_gbArmorFlag ? 0 : 1), theme._tsObjX, theme._tsObjY);
	_gbArmorFlag = false;
	type -= 1;
	Place_Obj3(theme, type, armorrnd);
	PlaceThemeMonsts(theme);
}

/**
 * Theme_GoatShrine initializes the goat shrine theme.
 *
 * @param themeId: theme id.
 */
static void Theme_GoatShrine(int themeId)
{
	int i, xx, yy, mtidx, x, y;
	const ThemeStruct &theme = themes[themeId];
	BYTE monstrnd;
    BYTE tv = theme._tsTransVal;

	xx = theme._tsObjX;
	yy = theme._tsObjY;
	AddObject(OBJ_GOATSHRINE, xx, yy);
	monstrnd = 8u * 32u * 32u / ThemeMonCount(theme);
	if (monstrnd == 0) monstrnd = 1;
	mtidx = mapGoatTypes[random_low(136, numGoatTypes)];
	for (i = 0; i < lengthof(offset_x); i++) {
		x = xx + offset_x[i];
		y = yy + offset_y[i];
        if (dTransVal[x][y] != tv) {
            dProgressErr() << QString("Theme_GoatShrine failed to check tv-mismatch at %1:%2. Room: %3:%4;%5:%6.").arg(x).arg(y).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
        }
        if (nSolidTable[dPiece[x][y]]) {
            dProgressErr() << QString("Theme_GoatShrine has a solid subtile at %1:%2. Room: %3:%4;%5:%6.").arg(x).arg(y).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
        }
		// assert(dTransVal[x][y] == tv && !nSolidTable[dPiece[x][y]]);
		if (random_low(0, monstrnd) == 0)
			PlaceMonsterAt(mtidx, x, y); // OPPOSITE(i)
	}
}

/**
 * Theme_Cauldron initializes the cauldron theme.
 *
 * @param themeId: theme id.
 */
static void Theme_Cauldron(int themeId)
{
	const ThemeStruct &theme = themes[themeId];

	AddObject(OBJ_CAULDRON, theme._tsObjX, theme._tsObjY);
	PlaceThemeMonsts(theme);
}

/**
 * Theme_MurkyFountain initializes the murky fountain theme.
 *
 * @param themeId: theme id.
 */
static void Theme_MurkyFountain(int themeId)
{
	const ThemeStruct &theme = themes[themeId];

	AddObject(OBJ_MURKYFTN, theme._tsObjX, theme._tsObjY);
	PlaceThemeMonsts(theme);
}

/**
 * Theme_TearFountain initializes the tear fountain theme.
 *
 * @param themeId: theme id.
 */
static void Theme_TearFountain(int themeId)
{
	const ThemeStruct &theme = themes[themeId];

	AddObject(OBJ_TEARFTN, theme._tsObjX, theme._tsObjY);
	PlaceThemeMonsts(theme);
}

/**
 * Theme_BrnCross initializes the burning cross theme.
 *
 * @param themeId: theme id.
 */
static void Theme_BrnCross(int themeId)
{
	const BYTE bcrossrnds[4] = { 5, 7, 3, 8 };
	const BYTE bcrossrnd = bcrossrnds[currLvl._dDunType - 1]; // TODO: use dType instead?
	const ThemeStruct &theme = themes[themeId];

	AddObject(OBJ_TBCROSS, theme._tsObjX, theme._tsObjY);
	Place_Obj3(theme, OBJ_TBCROSS, bcrossrnd);
	PlaceThemeMonsts(theme);
}

/**
 * Theme_WeaponRack initializes the weapon rack theme.
 *
 * @param themeId: theme id.
 */
static void Theme_WeaponRack(int themeId)
{
	int type;
	const BYTE weaponrnds[4] = { 6, 8, 5, 8 };
	const BYTE weaponrnd = weaponrnds[currLvl._dDunType - 1]; // TODO: use dType instead?
	const ThemeStruct &theme = themes[themeId];

	static_assert(OBJ_WEAPONRACKL - 2 == OBJ_WEAPONRACKR, "Theme_WeaponRack depends on the order of WEAPONRACKL/R");
	type = OBJ_WEAPONRACKL - 2 * random_(0, 2);
	static_assert(OBJ_WEAPONRACKL - 1 == OBJ_WEAPONRACKLN, "Theme_WeaponRack depends on the order of WEAPONRACKL(N)");
	static_assert(OBJ_WEAPONRACKR - 1 == OBJ_WEAPONRACKRN, "Theme_WeaponRack depends on the order of WEAPONRACKR(N)");
	AddObject(type - (_gbWeaponFlag ? 0 : 1), theme._tsObjX, theme._tsObjY);
	_gbWeaponFlag = false;
	type -= 1;
	Place_Obj3(theme, type, weaponrnd);
	PlaceThemeMonsts(theme);
}

/**
 * Theme_Lock locks the door of themes.
 *
 * @param themeId: theme id.
 */
static void Theme_Lock(int themeId)
{
	int xx, yy, oi, doi = -1;
	POS32 pos;
	const ThemeStruct &theme = themes[themeId];

	if (random_(0, 16) != 0) {
		return;
	}
	for (xx = theme._tsx1 - 1; xx <= theme._tsx2; xx++) {
		for (yy = theme._tsy1 - 1; yy <= theme._tsy2; yy++) {
			if (xx >= theme._tsx1 && xx < theme._tsx2 && yy >= theme._tsy1 && yy < theme._tsy2) continue;
			if (!nSolidTable[dPiece[xx][yy]]) {
				// dProgressWarn() << QString("Non-closed %1 at %2:%3 (pn:%4), %5:%6..%7:%8").arg(themeId).arg(xx).arg(yy).arg(dPiece[xx][yy]).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
				return;
			}
			oi = dObject[xx][yy];
			if (oi <= 0) continue;
			oi--;
			if (objects[oi]._oDoorFlag == ODT_NONE) continue;
			if (doi >= 0) {
				// dProgressWarn() << QString("Multidoor %1, %2:%3..%4:%5").arg(themeId).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
				return;
			}
			doi = oi;
		}
	}
	if (doi < 0) {
        dProgressErr() << QString("Unlockable %1, %2:%3..%4:%5").arg(themeId).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
		return;
	}
	while (true) {
		pos = RndLoc3x3();
		if (pos.x == 0)
			return;
        // assert(pos.x < theme._tsx1 || pos.x > theme._tsx2 || pos.y < theme._tsy1 || pos.y > theme._tsy2);
		if (!(pos.x < theme._tsx1 || pos.x > theme._tsx2 || pos.y < theme._tsy1 || pos.y > theme._tsy2))
        dProgressErr() << QString("Theme lock %1 at %2:%3, %4:%5..%6:%7").arg(themeId).arg(pos.x).arg(pos.y).arg(theme._tsx1).arg(theme._tsy1).arg(theme._tsx2).arg(theme._tsy2);
		break;
	}
	ObjAddDoorLock(pos.x, pos.y, doi);
}

/**
 * UpdateL4Trans sets each value of the transparency map to 1.
 */
/*static void UpdateL4Trans()
{
	int i;
	BYTE *pTmp;

	static_assert(sizeof(dTransVal) == MAXDUNX * MAXDUNY, "Linear traverse of dTransVal does not work in UpdateL4Trans.");
	pTmp = &dTransVal[0][0];
	for (i = 0; i < MAXDUNX * MAXDUNY; i++, pTmp++)
		if (*pTmp != 0)
			*pTmp = 1;
}*/

void CreateThemeRooms()
{
	int i;
	BYTE tv;
	// assert(currLvl._dLevelNum < DLV_HELL4 || (currLvl._dDynLvl && currLvl._dLevelNum == DLV_HELL4) || numthemes == 0); // there are no themes in hellfire (and on diablo-level)
	//gbInitObjFlag = true;
    for (i = 0; i < numthemes; i++) {
        tv = themes[i]._tsTransVal;
//        dProgress() << QString("Themeroom %1: %2:%3;%4:%5 type%6.").arg(i).arg(themes[i]._tsx1).arg(themes[i]._tsy1).arg(themes[i]._tsx2).arg(themes[i]._tsy2).arg(themes[i]._tsType);
        for (int xx = themes[i]._tsx1; xx < themes[i]._tsx2; xx++) {
            for (int yy = themes[i]._tsy1; yy < themes[i]._tsy2; yy++) {
                if (dTransVal[xx][yy] != tv && !nSolidTable[dPiece[xx][yy]]) {
                    dProgressErr() << QString("Themeroom %1 has a non-tv subtile at %2:%3. Room: %4:%5;%6:%7.").arg(i).arg(xx).arg(yy).arg(themes[i]._tsx1).arg(themes[i]._tsy1).arg(themes[i]._tsx2).arg(themes[i]._tsy2);
                }
                /*if ((xx == themes[i]._tsx1 || xx == themes[i]._tsx2 || yy == themes[i]._tsy1 || yy == themes[i]._tsy2)
                 && !nSolidTable[dPiece[xx][yy]]) {
                }*/
            }
        }
    }
    extern QElapsedTimer* timer;
    extern quint64 dt[16];
    dt[0] -= timer->nsecsElapsed();
	for (i = 0; i < numthemes; i++) {
        currThemeId = i;
		switch (themes[i]._tsType) {
		case THEME_BARREL:
			Theme_Barrel(i);
			break;
		case THEME_SHRINE:
			Theme_Shrine(i);
			break;
		case THEME_MONSTPIT:
			Theme_MonstPit(i);
			break;
		case THEME_SKELROOM:
			Theme_SkelRoom(i);
			break;
		case THEME_TREASURE:
			Theme_Treasure(i);
			break;
		case THEME_LIBRARY:
			Theme_Library(i);
			break;
		case THEME_TORTURE:
			Theme_Torture(i);
			break;
		case THEME_BLOODFOUNTAIN:
			Theme_BloodFountain(i);
			break;
		case THEME_DECAPITATED:
			Theme_Decap(i);
			break;
		case THEME_PURIFYINGFOUNTAIN:
			Theme_PurifyingFountain(i);
			break;
		case THEME_ARMORSTAND:
			Theme_ArmorStand(i);
			break;
		case THEME_GOATSHRINE:
			Theme_GoatShrine(i);
			break;
		case THEME_CAULDRON:
			Theme_Cauldron(i);
			break;
		case THEME_MURKYFOUNTAIN:
			Theme_MurkyFountain(i);
			break;
		case THEME_TEARFOUNTAIN:
			Theme_TearFountain(i);
			break;
		case THEME_BRNCROSS:
			Theme_BrnCross(i);
			break;
		case THEME_WEAPONRACK:
			Theme_WeaponRack(i);
			break;
		default:
			ASSUME_UNREACHABLE
			break;
		}
		Theme_Lock(i);
	}
    dt[0] += timer->nsecsElapsed();
    /*dt[1] -= timer->nsecsElapsed();
    dt[1] += timer->nsecsElapsed();
    dt[2] -= timer->nsecsElapsed();
    dt[2] += timer->nsecsElapsed();
    dt[3] -= timer->nsecsElapsed();
    dt[3] += timer->nsecsElapsed();*/
	//gbInitObjFlag = false;
	// TODO: why was this necessary in the vanilla code?
	//if (currLvl._dType == DTYPE_HELL && numthemes > 0) {
	//	UpdateL4Trans();
	//}
}
