#include "RevolvingWayObj.h"

/* 
 * Author: Gabbo
 * Class: RevolvingWayObj
 * Description:
 * Restoration of the scrapped RevolvingWay object from the first game, now turned into a Class.
 * It allows to freely rotate its assiged objects by dragging them with the player's cursor.
 * The player's jump function is restricted if the cursor is hovering on the object.
 * While the object is getting rotated, the player has the ability to lower the friction of the object
 * by holding the B button.
 * 
 * - Obj_arg0: The radius of the cursor's sensor, Default 500.
 * - Obj_arg1(bool): If true, the player has the ability to jump while hovering the cursor on the object.
*/

RevolvingWayHolder::RevolvingWayHolder(const char* pName) : NameObj(pName) {
	mRevolvMax = 32;
	mRevolvCount = 0;
	mRevolvPtrs = new RevolvingWayObj*[mRevolvMax];
}

void RevolvingWayHolder::registerRevolvingWay(RevolvingWayObj* pRevolv) {
	if (mRevolvCount >= mRevolvMax) {
        return;
    }
	mRevolvPtrs[mRevolvCount] = pRevolv;
	mRevolvCount++;
}

bool RevolvingWayHolder::isForbidJump() {
	for (s32 i = 0; i < mRevolvCount; i++) {
		if (mRevolvPtrs[i]->mIsPlayerForbidJumping) {
            return true;
        }
	}
	return false;
}

NameObj* createRevolvingWayHolder() {
    return new RevolvingWayHolder("RevolvingWayHolder");
}

RevolvingWayHolder* getRevolvingWayHolder() {
	if (!MR::isExistSceneObj(EXT_SCENE_OBJ_REVOLVING_WAY_HOLDER)) {
        return NULL;
    }
	return (RevolvingWayHolder*)MR::getSceneObjHolder()->getObj(EXT_SCENE_OBJ_REVOLVING_WAY_HOLDER);
}

bool isTriggerRevolvForbidJump() {
	RevolvingWayHolder* pHolder = getRevolvingWayHolder();
	if (pHolder == NULL) {
        return false;
    }
	return pHolder->isForbidJump();
}

//-------------------------------------------------------------------------------------------

namespace NrvRevolvingWay {
    FULL_NERVE(RevolvingWayNrvWait, RevolvingWayObj, Wait);
};

RevolvingWayObj::RevolvingWayObj(const char* pName) : MapObjActor(pName) {
    mRotateQuat.set(0.0f, 0.0f, 0.0f, 0.0f);
    mFriction.x = 0.0f;
    mFriction.y = 0.0f;
    mFriction.z = 0.0f;
    mRadius = 500.0f;
    mIsPlayerForbidJumping = false;
    mIsPlayerForbidJumpingSelection = false;
}

void RevolvingWayObj::init(const JMapInfoIter& rIter) {
    MapObjActor::init(rIter);
    MapObjActorInitInfo info;
    MapObjActorUtil::setupInitInfoSimpleMapObj(&info);
    MapObjActor::initialize(rIter, info); 
    MR::getJMapInfoArg0NoInit(rIter, &mRadius);
    MR::getJMapInfoArg1NoInit(rIter, &mIsPlayerForbidJumpingSelection);
    initNerve(&NrvRevolvingWay::RevolvingWayNrvWait::sInstance, 0);
    MR::makeQuatFromRotate(&mRotateQuat, this);
    MR::initStarPointerTarget(this, mRadius, TVec3f(0.0f, 0.0f, 0.0f));
    registerToHolder();
    makeActorAppeared();

    if (mRadius <= 0) {
        mRadius = 500.0f;
    }
}

void RevolvingWayObj::control() {
    addAccelMoment();
    MR::rotateQuatMoment(&mRotateQuat, mFriction);
    f32 friction = MR::testCorePadButtonB(0) ? 0.98f : 0.9f;
    mFriction *= friction; 
    if (!mIsPlayerForbidJumpingSelection) {
        mIsPlayerForbidJumping = MR::isStarPointerPointing(this, 0, true, NULL);        
    }   
}

void RevolvingWayObj::calcAndSetBaseMtx() {
    MR::setBaseTRMtx(this, mRotateQuat);
}

void RevolvingWayObj::exeWait() {
    if (MR::isStarPointerPointing(this, 0, true, NULL)) {
        MR::requestStarPointerModeBlueStarReady(this);
        MR::disableStarPointerShootStarPiece();
    }
}

void RevolvingWayObj::addAccelMoment() {
    TVec3f rotateMoment;
    if (MR::isStarPointerPointing(this, 0, true, NULL)) {
        if (MR::testCorePadButtonA(0) && MR::calcStarPointerStrokeRotateMoment(&rotateMoment, mTranslation, mRadius, 0) && !MR::isActorOnPlayer(this)) {
            TVec3f stack_8;
            stack_8.set(rotateMoment);
            stack_8 *= 0.04f;
            JMathInlineVEC::PSVECAdd(mFriction, stack_8, mFriction);
            f32 mag = PSVECMag(mFriction); 
            if (mag > 0.15f) {
                mFriction *= (0.15f / mag);
            }    
        }
    } 
}

void RevolvingWayObj::registerToHolder() {
    RevolvingWayHolder* pHolder = (RevolvingWayHolder*)MR::createSceneObj(EXT_SCENE_OBJ_REVOLVING_WAY_HOLDER);
    pHolder->registerRevolvingWay(this);
}

extern "C" {
    bool __kAutoMap_80399D30(Mario *);
}

bool isForbidPlayerJump(Mario* pMario) {    
    if (isTriggerRevolvForbidJump()) 
        return true;
    return __kAutoMap_80399D30(pMario);
}

kmCall(0x803992AC, isForbidPlayerJump);