#pragma once

#include "syati.h"

#define EXT_SCENE_OBJ_REVOLVING_WAY_HOLDER 22

class RevolvingWayObj;

class RevolvingWayHolder : public NameObj {
public:
    RevolvingWayHolder(const char* pName);
	void registerRevolvingWay(RevolvingWayObj* pRevolv);
	bool isForbidJump();

	s32 mRevolvMax;
	s32 mRevolvCount;
	RevolvingWayObj** mRevolvPtrs;
    bool mIsMarioPointing;
};

NameObj* createRevolvingWayHolder();
RevolvingWayHolder* getRevolvingWayHolder();
bool isRevolvingWayForbidJump();

class RevolvingWayObj : public MapObjActor {
public:
    RevolvingWayObj(const char *);

    virtual void init(const JMapInfoIter &);
    virtual void calcAndSetBaseMtx();
    virtual void control();

    void exeWait();
    void addAccelMoment();
    void registerToHolder();

    TQuat4f mRotateQuat;
    TVec3f mFriction;
    f32 mRadius;
    bool mIsPlayerForbidJumping;
    bool mIsPlayerForbidJumpingSelection;
};