/**
 * d_a_npc_co1.cpp
 * NPC - Prince Komali (before Dragon Roost Cavern)
 */

#include "d/dolzel_rel.h" // IWYU pragma: keep
#include "d/actor/d_a_npc_co1.h"
#include "res/Object/Co.h"
#include "d/d_snap.h"

class daNpc_Co1_HIO_c : public mDoHIO_entry_c {
public:
    daNpc_Co1_HIO_c();
    virtual ~daNpc_Co1_HIO_c() {
    }
    void genMessage(JORMContext* ctx) {
        UNUSED(ctx);
    }

public:
    /* 0x04 */ s8 field_0x04;
    /* 0x05 */ u8 field_0x05[0x08 - 0x05];
    /* 0x08 */ s32 field_0x08;
    /* 0x0C */ s16 mMaxHeadX;
    /* 0x0E */ s16 mMaxHeadY;
    /* 0x10 */ s16 mMinHeadX;
    /* 0x12 */ s16 mMinHeadY;
    /* 0x14 */ s16 mMaxBackboneX;
    /* 0x16 */ s16 mMaxBackboneY;
    /* 0x18 */ s16 mMinBackboneX;
    /* 0x1A */ s16 mMinBackboneY;
    /* 0x1C */ s16 mMaxTurnStep;
    /* 0x1E */ s16 mCalcAngleTarget;
    /* 0x20 */ f32 mAttPosOffsetY;
    /* 0x24 */ u16 field_0x24;
    /* 0x26 */ csXyz mPearlColor;
    /* 0x2C */ f32 mPearlLightMax;
    /* 0x30 */ f32 mPearlLightMin;
    /* 0x34 */ s16 mPearlLightStep;
    /* 0x36 */ s16 mPearlAlpha;
}; // Size: 0x38

static daNpc_Co1_HIO_c l_HIO;

/* 000000EC-00000150       .text __ct__15daNpc_Co1_HIO_cFv */
daNpc_Co1_HIO_c::daNpc_Co1_HIO_c() {
    static u32 a_prm_tbl[] = { 0x20002328, 0xE000DCD8, 0x00000000, 0x00000000, 0x04000400, 0x42B60000,
                               0x000000FF, 0x00960000, 0x42200000, 0x41A00000, 0x02000040 };
    memcpy(&mMaxHeadX, a_prm_tbl, 0x2C);
    field_0x04 = -1;
    field_0x08 = -1;
}

static char* l_evn_tbl[] = {
    "Prl_Flw",
    "Contact",
    "Red_Ltr",
};

/* 00000198-000001E4       .text nodeCallBack_Co1__FP7J3DNodei */
static BOOL nodeCallBack_Co1(J3DNode* i_node, int i_calcTiming) {
    if (i_calcTiming == J3DNodeCBCalcTiming_In) {
        if (j3dSys.getModel()->getUserArea() != NULL) {
            reinterpret_cast<daNpc_Co1_c*>(j3dSys.getModel()->getUserArea())->nodeCo1Control(i_node, j3dSys.getModel());
        }
    }
    return TRUE;
}

/* 000001E4-00000334       .text nodeCo1Control__11daNpc_Co1_cFP7J3DNodeP8J3DModel */
void daNpc_Co1_c::nodeCo1Control(J3DNode* i_node, J3DModel* i_model) {
    static cXyz a_eye_pos_off(14.0f, 18.0f, 0.0f);
    s32 jntNo = ((J3DJoint*)i_node)->getJntNo();
    mDoMtx_stack_c::copy(i_model->getAnmMtx(jntNo));
    if (jntNo == m_hed_jnt_num) {
        mDoMtx_stack_c::XrotM(m_jnt.getHead_y());
        mDoMtx_stack_c::ZrotM(-m_jnt.getHead_x());
        mDoMtx_stack_c::multVec(&a_eye_pos_off, &mEyePos);
    }
    if (jntNo == m_bbone_jnt_num) {
        mDoMtx_stack_c::XrotM(m_jnt.getBackbone_y());
        mDoMtx_stack_c::ZrotM(-m_jnt.getBackbone_x());
    }
    cMtx_copy(mDoMtx_stack_c::get(), j3dSys.mCurrentMtx);
    i_model->setAnmMtx(jntNo, mDoMtx_stack_c::get());
}

/* 00000370-00000410       .text init_CO1_0__11daNpc_Co1_cFv */
bool daNpc_Co1_c::init_CO1_0() {
    bool res = dComIfGs_isSymbol(1) == FALSE;
    if (res) {
#if VERSION > VERSION_DEMO
        fopAcM_OffStatus(this, fopAcStts_NOCULLEXEC_e);
        fopAcM_OnStatus(this, fopAcStts_UNK4000_e);
#endif
        set_action(&daNpc_Co1_c::wait_action1, NULL);
    }
    return res;
}

/* 00000410-00000588       .text createInit__11daNpc_Co1_cFv */
bool daNpc_Co1_c::createInit() {
    for (int i = 0; i < 3; i++) {
        mEventIdTable[i] = dComIfGp_evmng_getEventIdx(l_evn_tbl[i]);
    }
    attention_info.flags = fopAc_Attn_ACTION_SPEAK_e | fopAc_Attn_LOCKON_TALK_e;
    attention_info.distances[fopAc_Attn_TYPE_TALK_e] = 0x46;
    attention_info.distances[fopAc_Attn_TYPE_SPEAK_e] = 0x45;
    gravity = -4.5f;
    mLookAtPos = current.pos;
    mHeadOnlyFollow = true;
    mEventCut.setActorInfo2("Co1", this);
    mAnmNum = 0xB;

    bool init_success;
    switch (mSpecificType) {
        case 0:
            init_success = init_CO1_0();
            break;
        default:
            init_success = false;
            break;
    }

    if (init_success) {
        shape_angle = current.angle;
    } else {
        return false;
    }

    mStts.Init(0xFF, 0xFF, this);
    mCyl.SetStts(&mStts);
    mCyl.Set(dNpc_cyl_src);
    mpMorf->setMorf(0.0f);
    setMtx(true);
    return true;
}

/* 00000588-000008E4       .text setMtx__11daNpc_Co1_cFb */
void daNpc_Co1_c::setMtx(bool i_param1) {
    if (!mbInDemo) {
        plyTexPttrnAnm();
        mbMorfAnimStopped = mpMorf->play(&eyePos, 0, 0);
        mpPearlMorf->setFrame(mpMorf->getFrame());
        if (mpMorf->getFrame() < mFrame) {
            mbMorfAnimStopped = 1;
        }
        mFrame = mpMorf->getFrame();
        mObjAcch.CrrPos(*dComIfG_Bgsp());
        switch (mAnmNum) {
            case 8:
                mbDrawItem = mpMorf->getFrame() >= 15.0f;
                break;
            case 4:
                mbDrawItem = 1;
                break;
            default:
                mbDrawItem = 0;
                break;
        }
    }
    tevStr.mRoomNo = dComIfG_Bgsp()->GetRoomId(mObjAcch.m_gnd);
    tevStr.mEnvrIdxOverride = dComIfG_Bgsp()->GetPolyColor(mObjAcch.m_gnd);

    mDoMtx_stack_c::transS(current.pos.x, current.pos.y, current.pos.z);
    mDoMtx_stack_c::YrotM(current.angle.y);
    mpMorf->getModel()->setBaseTRMtx(mDoMtx_stack_c::get());
    mpMorf->calc();

    mDoMtx_stack_c::copy(mpMorf->getModel()->getAnmMtx(m_bbone_jnt_num));
    mpPearlMorf->getModel()->setBaseTRMtx(mDoMtx_stack_c::get());
    mpPearlMorf->calc();

    if (mbDrawItem) {
        mDoMtx_stack_c::copy(mpMorf->getModel()->getAnmMtx(m_hnd_R_jnt_num));
        mpItemModel->setBaseTRMtx(mDoMtx_stack_c::get());
        mpItemModel->calc();
    }
    mDoMtx_stack_c::copy(mpPearlMorf->getModel()->getAnmMtx(m_prl_jnt_num));
    mDoMtx_multVecZero(mDoMtx_stack_c::get(), &mPearlPos);
    mPearlLight.mPos = mPearlPos;
    mPearlLight.mColor.r = l_HIO.mPearlColor.x;
    mPearlLight.mColor.g = l_HIO.mPearlColor.y;
    mPearlLight.mColor.b = l_HIO.mPearlColor.z;
    mPearlAngle += l_HIO.mPearlLightStep;
    mPearlPulse = std::fabsf(JMASSin(mPearlAngle));

    f32 range = cLib_minLimit(l_HIO.mPearlLightMax - l_HIO.mPearlLightMin, 0.0f);
    mPearlLight.mPower = cLib_minLimit(l_HIO.mPearlLightMin + range * mPearlPulse, 0.001f);
    setAttention(i_param1);
}

/* 000008E4-000008F8       .text anmNum_toResID__11daNpc_Co1_cFi */
u32 daNpc_Co1_c::anmNum_toResID(int i_idx) {
    static const u32 a_bck_resID_tbl[] = { dRes_ID_CO_BCK_CO_WAIT01_e,  dRes_ID_CO_BCK_CO_WAIT02_e, dRes_ID_CO_BCK_CO_MIGAMAE_e, dRes_ID_CO_BCK_CO_OKIRU_e,
                                           dRes_ID_CO_BCK_CO_READ_e,    dRes_ID_CO_BCK_CO_TALK01_e, dRes_ID_CO_BCK_CO_TALK02_e,  dRes_ID_CO_BCK_CO_SWAIT01_e,
                                           dRes_ID_CO_BCK_CO_UKETORI_e, dRes_ID_CO_BCK_CO_OKIRU_e,  dRes_ID_CO_BCK_CO_MIGAMAE_e };
    return a_bck_resID_tbl[i_idx];
}

/* 000008F8-0000090C       .text anmNum_toResID_prl__11daNpc_Co1_cFi */
u32 daNpc_Co1_c::anmNum_toResID_prl(int i_idx) {
    static const u32 a_bck_resID_tbl[] = { dRes_ID_CO_BCK_COPEAL_WAIT01_e, dRes_ID_CO_BCK_COPEAL_WAIT02_e,  dRes_ID_CO_BCK_COPEAL_MIGAMAE_e,
                                           dRes_ID_CO_BCK_COPEAL_OKIRU_e,  dRes_ID_CO_BCK_COPEAL_READ_e,    dRes_ID_CO_BCK_COPEAL_TALK01_e,
                                           dRes_ID_CO_BCK_COPEAL_TALK02_e, dRes_ID_CO_BCK_COPEAL_SWAIT01_e, dRes_ID_CO_BCK_COPEAL_UKETORI_e,
                                           dRes_ID_CO_BCK_COPEAL_OKIRU_e,  dRes_ID_CO_BCK_COPEAL_MIGAMAE_e };
    return a_bck_resID_tbl[i_idx];
}

/* 0000090C-00000920       .text btpNum_toResID__11daNpc_Co1_cFi */
u32 daNpc_Co1_c::btpNum_toResID(int i_idx) {
    static const u32 a_btp_resID_tbl[] = { dRes_ID_CO_BTP_FUAN_e,   dRes_ID_CO_BTP_KIRI_e,  dRes_ID_CO_BTP_NIKO_e,   dRes_ID_CO_BTP_OKORI_e,
                                           dRes_ID_CO_BTP_NAGAME_e, dRes_ID_CO_BTP_OKIRU_e, dRes_ID_CO_BTP_MIGAMAE_e };

    return a_btp_resID_tbl[i_idx];
}

/* 00000920-00000A30       .text setBtp__11daNpc_Co1_cFbi */
bool daNpc_Co1_c::setBtp(bool i_modify, int i_btpNum) {
    J3DModelData* model_data = mpMorf->getModel()->getModelData();
    int resID = btpNum_toResID(i_btpNum);
    m_hed_tex_pttrn = reinterpret_cast<J3DAnmTexPattern*>(dComIfG_getObjectIDRes("Co", resID));
    JUT_ASSERT(DEMO_SELECT(0x1CC, 0x1CE), m_hed_tex_pttrn != NULL);
    int initVal = mBtpAnim.init(model_data, m_hed_tex_pttrn, 1, 2, 1.0f, 0, -1, i_modify, 0);
    bool o_retval = initVal == 1;
    if (o_retval) {
        mBlinkFrame = 0;
        mBlinkTimer = 0;
    }
    return o_retval;
}

/* 00000A30-00000B30       .text setBtk__11daNpc_Co1_cFb */
bool daNpc_Co1_c::setBtk(bool i_modify) {
    J3DModelData* model_data = mpPearlMorf->getModel()->getModelData();
    m_prl_btk = (J3DAnmTextureSRTKey*)dComIfG_getObjectIDRes("Co", dRes_ID_CO_BTK_CO_PEAL_e);
    JUT_ASSERT(DEMO_SELECT(0x1E8, 0x1EA), m_prl_btk != NULL);
    bool ret = mPearlBtkAnm.init(model_data, m_prl_btk, 1, 2, 1.0f, 0, -1, i_modify, 0) == TRUE;
    if (ret) {
        mPearlBtkFrame = 0;
    }
    return ret;
}

/* 00000B30-00000B58       .text iniTexPttrnAnm__11daNpc_Co1_cFb */
bool daNpc_Co1_c::iniTexPttrnAnm(bool i_modify) {
    return setBtp(i_modify, mBtpNum);
}

/* 00000B58-00000C44       .text plyTexPttrnAnm__11daNpc_Co1_cFv */
void daNpc_Co1_c::plyTexPttrnAnm() {
    mPearlBtkFrame++;
    if (mPearlBtkFrame >= m_prl_btk->getFrameMax()) {
        mPearlBtkFrame = 0;
    }
    if (mBtpNum == 6 || mBtpNum == 5 || !cLib_calcTimer(&mBlinkTimer)) {
        mBlinkFrame++;
        if (mBlinkFrame >= m_hed_tex_pttrn->getFrameMax()) {
            if (mBtpNum == 6 || mBtpNum == 5) {
                mBlinkFrame = m_hed_tex_pttrn->getFrameMax();
            } else {
                mBlinkTimer = cM_rndF(60.0f) + 30.0f;
                mBlinkFrame = 0;
            }
        }
    }
}

/* 00000C44-00000C80       .text setAnm_tex__11daNpc_Co1_cFSc */
void daNpc_Co1_c::setAnm_tex(s8 i_param1) {
    if (mBtpNum != i_param1) {
        mBtpNum = i_param1;
        iniTexPttrnAnm(true);
    }
}

/* 00000C80-00000D64       .text setAnm_anm__11daNpc_Co1_cFPQ211daNpc_Co1_c9anm_prm_c */
BOOL daNpc_Co1_c::setAnm_anm(daNpc_Co1_c::anm_prm_c* i_anmPrmP) {
    if (mAnmNum == i_anmPrmP->anmNum) {
        return TRUE;
    }
    mAnmNum = i_anmPrmP->anmNum;
    u32 resID = anmNum_toResID(mAnmNum);
    dNpc_setAnmIDRes(mpMorf, i_anmPrmP->loopMode, i_anmPrmP->morf, i_anmPrmP->speed, resID, -1, "Co");
    u32 prlResID = anmNum_toResID_prl(mAnmNum);
    dNpc_setAnmIDRes(mpPearlMorf, i_anmPrmP->loopMode, 0.0f, 0.0f, prlResID, -1, "Co");
    mFrame = 0.0f;
    field_0x809 = 0;
    mbMorfAnimStopped = 0;
    return TRUE;
}

/* 00000D64-00000DD0       .text setAnm_NUM__11daNpc_Co1_cFii */
void daNpc_Co1_c::setAnm_NUM(int i_idx, int i_flag) {
    static anm_prm_c a_anm_prm_tbl[] = {
        { 0, 0, 8.0f, 1.0f, 2 }, { 1, 4, 8.0f, 1.0f, 2 }, { 2, 6, 8.0f, 1.0f, 0 }, { 3, 5, 8.0f, 1.0f, 0 },  { 4, 4, 8.0f, 1.0f, 2 },   { 5, 0, 8.0f, 1.0f, 2 },
        { 6, 3, 8.0f, 1.0f, 2 }, { 7, 4, 8.0f, 1.0f, 2 }, { 8, 0, 8.0f, 1.0f, 0 }, { 9, 5, 8.0f, -1.0f, 0 }, { 10, 6, 8.0f, -1.0f, 0 }, { 7, 0, 8.0f, 1.0f, 2 },
    };
    if (i_flag != 0) {
        setAnm_tex(a_anm_prm_tbl[i_idx].btpNum);
    }
    setAnm_anm(&a_anm_prm_tbl[i_idx]);
}

/* 00000DD0-00000E50       .text setAnm__11daNpc_Co1_cFv */
bool daNpc_Co1_c::setAnm() {
    static anm_prm_c a_anm_prm_tbl[] = { { -1, -1, 0.0f, 0.0f, -1 }, { 1, 4, 8.0f, 1.0f, 2 },    { -1, -1, 0.0f, 0.0f, -1 }, { 3, 5, 8.0f, 1.0f, 0 },
                                         { 7, 0, 8.0f, 1.0f, 2 },    { -1, -1, 0.0f, 0.0f, -1 }, { 4, 4, 8.0f, 1.0f, 2 },    { 10, 6, 8.0f, -1.0f, 0 } };
    if (a_anm_prm_tbl[mStatus].btpNum >= 0) {
        setAnm_tex(a_anm_prm_tbl[mStatus].btpNum);
    }
    if (a_anm_prm_tbl[mStatus].anmNum >= 0) {
        setAnm_anm(&a_anm_prm_tbl[mStatus]);
    }
    return true;
}

/* 00000E50-00000E54       .text chg_anmTag__11daNpc_Co1_cFv */
void daNpc_Co1_c::chg_anmTag() {
    return;
}

/* 00000E54-00000E58       .text control_anmTag__11daNpc_Co1_cFv */
void daNpc_Co1_c::control_anmTag() {
    return;
}

/* 00000E58-00000EF8       .text chg_anmAtr__11daNpc_Co1_cFUc */
void daNpc_Co1_c::chg_anmAtr(u8 i_param1) {
    if (i_param1 >= 14 || i_param1 == mAnmAtr) {
        return;
    }
    mLookBackState = 1;
    switch (i_param1) {
        case 3:
        case 4:
        case 5:
        case 7:
        case 11:
            mLookBackState = 0;
            break;
        case 13:
            set_target(1);
            break;
    }
    mAnmAtr = i_param1;
    setAnm_ATR(1);
}

/* 00000EF8-00000FF4       .text control_anmAtr__11daNpc_Co1_cFv */
void daNpc_Co1_c::control_anmAtr() {
    switch (mAnmAtr) {
        case 2:
            if (mbMorfAnimStopped) {
                setAnm_NUM(7, 1);
                mAnmAtr = 6;
            }
            break;
        case 3:
            if (mbMorfAnimStopped) {
                setAnm_NUM(4, 1);
                mAnmAtr = 10;
            }
            break;
        case 7:
            if (mbMorfAnimStopped) {
                setAnm_NUM(6, 1);
                mAnmAtr = 5;
            }
            break;
        case 8:
            if (mbMorfAnimStopped) {
                setAnm_NUM(7, 1);
                mAnmAtr = 6;
            }
            break;
        case 9:
            if (mbMorfAnimStopped) {
                setAnm_NUM(1, 1);
                mAnmAtr = 1;
            }
            break;
        case 13:
            break;
    }
}

/* 00000FF4-0000105C       .text setAnm_ATR__11daNpc_Co1_cFi */
void daNpc_Co1_c::setAnm_ATR(int i_param1) {
    static anm_prm_c a_anm_prm_tbl[] = {
        { 0, 0, 8.0f, 1.0f, 2 }, { 1, 4, 8.0f, 1.0f, 2 }, { 3, 5, 8.0f, 1.0f, 0 }, { 8, 0, 8.0f, 1.0f, 0 },   { 5, 0, 8.0f, 1.0f, 2 },
        { 6, 3, 8.0f, 1.0f, 2 }, { 7, 4, 8.0f, 1.0f, 2 }, { 2, 6, 8.0f, 1.0f, 0 }, { 10, 6, 8.0f, -1.0f, 0 }, { 9, 5, 8.0f, -1.0f, 0 },
        { 4, 4, 8.0f, 1.0f, 2 }, { 5, 4, 8.0f, 1.0f, 2 }, { 5, 0, 8.0f, 1.0f, 2 }, { 6, 3, 8.0f, 1.0f, 2 },
    };
    if (i_param1) {
        setAnm_tex(a_anm_prm_tbl[mAnmAtr].btpNum);
    }
    setAnm_anm(&a_anm_prm_tbl[mAnmAtr]);
}

/* 0000105C-00001120       .text anmAtr__11daNpc_Co1_cFUs */
void daNpc_Co1_c::anmAtr(u16 i_param1) {
    switch (i_param1) {
        case 0x6:
            {
                if (field_0x863 == 0) {
                    mAnmAtr = -1;
                    chg_anmAtr(dComIfGp_getMesgAnimeAttrInfo());
                    field_0x863++;
                }
                u32 tagInfo = dComIfGp_getMesgAnimeTagInfo();
                dComIfGp_clearMesgAnimeTagInfo();
                if (tagInfo != 0xFF && mAnmTag != tagInfo) {
                    mAnmTag = tagInfo;
                    chg_anmTag();
                }
                break;
            }
        case 0xE:
            field_0x863 = 0;
            break;
    }
    control_anmTag();
    control_anmAtr();
}

/* 00001120-000011B8       .text eventOrder__11daNpc_Co1_cFv */
void daNpc_Co1_c::eventOrder() {
    if (mTalkOrder == 1 || mTalkOrder == 2) {
        eventInfo.onCondition(dEvtCnd_CANTALK_e);
        eventInfo.onCondition(dEvtCnd_CANTALKITEM_e);
        if (mTalkOrder == 1) {
            fopAcM_orderSpeakEvent(this);
        }
    } else if (mTalkOrder >= 3) {
        mEventIdx = mTalkOrder - 3;
        fopAcM_orderOtherEventId(this, mEventIdTable[mEventIdx]);
    }
}

/* 000011B8-00001288       .text checkOrder__11daNpc_Co1_cFv */
void daNpc_Co1_c::checkOrder() {
    if (eventInfo.checkCommandDemoAccrpt()) {
        if (dComIfGp_evmng_startCheck(mEventIdTable[mEventIdx])) {
            switch (mEventIdx) {
                case 1:
#if VERSION > VERSION_DEMO
                    fopAcM_OffStatus(this, fopAcStts_UNK4000_e);
#endif
                    break;
                case 2:
                    mLookBackState = 0;
                    break;
                case 0:
                    break;
            }
            mTalkOrder = 0;
        }
    } else if (eventInfo.getCommand() == dEvtCmd_INTALK_e && (mTalkOrder == 1 || mTalkOrder == 2)) {
        mTalkOrder = 0;
        mbTalking = true;
    }
}

/* 00001288-000013AC       .text setCollision_SP___11daNpc_Co1_cFv */
void daNpc_Co1_c::setCollision_SP_() {
    cXyz pos, temp;
    f32 radius, height;
    if (!mbTalking) {
        if (mAnmNum == 1) {
            mDoMtx_stack_c::transS(current.pos);
            mDoMtx_stack_c::YrotM(current.angle.y);
            temp.set(0.0f, 0.0f, -20.0f);
            radius = 70.0f;
            height = 60.0f;
            mDoMtx_stack_c::multVec(&temp, &pos);
        } else {
            pos.set(current.pos.x, current.pos.y, current.pos.z);
            radius = 40.0f;
            height = 90.0f;
        }
        mCyl.SetC(pos);
        mCyl.SetR(radius);
        mCyl.SetH(height);
        dComIfG_Ccsp()->Set(&mCyl);
    }
}

/* 000013AC-000014B8       .text set_target__11daNpc_Co1_cFi */
void daNpc_Co1_c::set_target(int i_param1) {
    switch (i_param1) {
        case 0:
            mLookBackState = 0;
            break;
        case 1:
            cXyz pos = dNpc_playerEyePos(-20.0f);
            f32 distance = fopAcM_searchActorDistance(this, dComIfGp_getPlayer(0));
            s16 angle = fopAcM_searchActorAngleY(this, dComIfGp_getPlayer(0));
#if VERSION == VERSION_DEMO
            angle -= 0x2000;
            mDoMtx_stack_c::transS(current.pos.x, pos.y, current.pos.z);
#else
            mDoMtx_stack_c::transS(current.pos.x, pos.y, current.pos.z);
            angle -= 0x2000;
#endif
            mDoMtx_stack_c::YrotM(angle);
            pos.set(0.0f, 0.0f, distance);
            mDoMtx_stack_c::multVec(&pos, &mLookAtPos);
            mLookBackState = 2;
            break;
    }
}

/* 000014B8-00001554       .text chk_talk__11daNpc_Co1_cFv */
bool daNpc_Co1_c::chk_talk() {
    bool ret = true;
    mItemNo = dItemNo_NONE_e;
    if (dComIfGp_event_chkTalkXY()) {
        if (dComIfGp_evmng_ChkPresentEnd()) {
            mItemNo = dComIfGp_event_getPreItemNo();
        } else {
            ret = false;
        }
    }
    return ret;
}

/* 00001554-00001594       .text chk_partsNotMove__11daNpc_Co1_cFv */
bool daNpc_Co1_c::chk_partsNotMove() {
    return mJointHeadY == m_jnt.getHead_y() && mJointBackboneY == m_jnt.getBackbone_y() && mActorAngleY == current.angle.y;
}

/* 00001594-00001734       .text lookBack__11daNpc_Co1_cFv */
void daNpc_Co1_c::lookBack() {
    cXyz dstPos;
    cXyz* dstPos_p;
    cXyz src_pos;
    s16 desiredYrot;
    mJointHeadY = m_jnt.getHead_y();
    mJointBackboneY = m_jnt.getBackbone_y();
    mActorAngleY = current.angle.y;
    src_pos.x = current.pos.x;
    src_pos.y = current.pos.y;
    src_pos.z = current.pos.z;
    src_pos.y = eyePos.y;
    dstPos.set(0.0f, 0.0f, 0.0f);
    dstPos_p = NULL;
    desiredYrot = current.angle.y;
    bool headOnlyFollow = mHeadOnlyFollow;

    switch (mLookBackState) {
        case 1:
            dstPos = dNpc_playerEyePos(-20.0f);
            dstPos_p = &dstPos;
            src_pos.x = current.pos.x;
            src_pos.y = current.pos.y;
            src_pos.z = current.pos.z;
            src_pos.y = eyePos.y;
            break;
        case 2:
            dstPos.set(mLookAtPos);
            dstPos_p = &dstPos;
            src_pos.x = current.pos.x;
            src_pos.y = current.pos.y;
            src_pos.z = current.pos.z;
            src_pos.y = eyePos.y;
            break;
        case 3:
            desiredYrot = mTargetYRot;
            break;
    }
    cLib_addCalcAngleS2(&mLookAtMaxVel, l_HIO.mCalcAngleTarget, 4, 0x800);
    if (!m_jnt.trnChk()) {
        mLookAtMaxVel = 0;
    }
    m_jnt.lookAtTarget(&current.angle.y, dstPos_p, src_pos, desiredYrot, mLookAtMaxVel, headOnlyFollow);
}

/* 00001734-000017EC       .text next_msgStatus__11daNpc_Co1_cFPUl */
u16 daNpc_Co1_c::next_msgStatus(u32* i_msg_no) {
    u16 msg_status = fopMsgStts_MSG_CONTINUES_e;
    switch (*i_msg_no) {
        case 0x183E:
            *i_msg_no = 0x183F;
            break;
        case 0x183F:
            *i_msg_no = 0x1840;
            break;
        case 0x1841:
            *i_msg_no = 0x1842;
            break;
        case 0x1842:
            *i_msg_no = 0x1843;
            break;
        case 0x1843:
            *i_msg_no = 0x1844;
            break;
        case 0x1844:
            *i_msg_no = 0x1845;
            break;
        case 0x1845:
            *i_msg_no = 0x1846;
            break;
        case 0x1846:
            *i_msg_no = 0x1847;
            break;
        case 0x1847:
            *i_msg_no = 0x1848;
            break;
        case 0x1849:
            *i_msg_no = 0x184A;
            break;
        case 0x184A:
            *i_msg_no = 0x184B;
            break;
        default:
            msg_status = fopMsgStts_MSG_ENDS_e;
            break;
    }
    return msg_status;
}

/* 000017EC-00001894       .text getMsg_CO1_0__11daNpc_Co1_cFv */
u32 daNpc_Co1_c::getMsg_CO1_0() {
    if (mItemNo == dItemNo_FATHER_LETTER_e) {
        return 0x183C;
    }
    if (mItemNo != dItemNo_NONE_e) {
        return 0x183B;
    }
    if (mbGotLetter) {
        return 0x183E;
    }
    if (dNpc_chkLetterPassed()) {
        return dComIfGs_isEventBit(dSv_event_flag_c::UNK_0F04) ? 0x1849 : 0x1841;
    }
    return dComIfGs_isEventBit(dSv_event_flag_c::UNK_0F08) ? 0x183A : 0x1839;
}

/* 00001894-000018D0       .text getMsg__11daNpc_Co1_cFv */
u32 daNpc_Co1_c::getMsg() {
    u32 ret = 0;
    switch (mSpecificType) {
        case 0:
            ret = getMsg_CO1_0();
            break;
    }
    return ret;
}

/* 000018D0-00001950       .text chkAttention__11daNpc_Co1_cFv */
bool daNpc_Co1_c::chkAttention() {
    dAttention_c& attention = dComIfGp_getAttention();
    if (attention.LockonTruth()) {
        return this == attention.LockonTarget(0);
    } else {
        return this == attention.ActionTarget(0);
    }
}

/* 00001950-00001A44       .text setAttention__11daNpc_Co1_cFb */
void daNpc_Co1_c::setAttention(bool i_setEyePos) {
    if (mAnmNum == 1) {
        mDoMtx_stack_c::transS(current.pos.x, current.pos.y, current.pos.z);
        mDoMtx_stack_c::YrotM(current.angle.y);
        cXyz vec(0.0f, 60.0f, -50.0f);
        mDoMtx_stack_c::multVec(&vec, &attention_info.position);
    } else {
        f32 offset = l_HIO.mAttPosOffsetY;
        attention_info.position.set(current.pos.x, current.pos.y + offset, current.pos.z);
    }
    if (!mbSetEyePos && !i_setEyePos) {
        return;
    }

    eyePos.set(mEyePos.x, mEyePos.y, mEyePos.z);
}

/* 00001A44-00001A60       .text charDecide__11daNpc_Co1_cFi */
bool daNpc_Co1_c::charDecide(int) {
    mType = 0;
    mSpecificType = -1;
    mSpecificType = 0;
    return true;
}

/* 00001A60-00001A9C       .text eInit_MDR___11daNpc_Co1_cFv */
void daNpc_Co1_c::eInit_MDR_() {
    setAnm_NUM(10, 1);
    mLookBackState = 0;
}

/* 00001A9C-00001AC4       .text eInit_RED_LTR___11daNpc_Co1_cFv */
void daNpc_Co1_c::eInit_RED_LTR_() {
    setAnm_NUM(8, 1);
}

/* 00001AC4-00001B50       .text event_actionInit__11daNpc_Co1_cFi */
void daNpc_Co1_c::event_actionInit(int i_param1) {
    int* actNo = dComIfGp_evmng_getMyIntegerP(i_param1, "ActNo");
    if (actNo != NULL) {
        mActNo = *actNo;
        switch (mActNo) {
            case 0:
                eInit_MDR_();
                break;
            case 1:
                eInit_RED_LTR_();
                break;
        }
    }
}

/* 00001B50-00001BA8       .text eMove_MDR___11daNpc_Co1_cFv */
bool daNpc_Co1_c::eMove_MDR_() {
    bool finished = (int)mpMorf->getFrame() == 0;
    if (finished) {
        setAnm_NUM(11, 1);
    }
    return finished;
}

/* 00001BA8-00001C34       .text eMove_RED_LTR___11daNpc_Co1_cFv */
bool daNpc_Co1_c::eMove_RED_LTR_() {
    bool ret = false;
    if (mbMorfAnimStopped) {
        switch (mAnmNum) {
            case 8:
                setAnm_NUM(4, 1);
                break;
            case 4:
                mPrevStatus = 7;
                setStt(2);
                ret = true;
                break;
            default:
                setAnm_NUM(8, 1);
                break;
        }
    }
    return ret;
}

/* 00001C34-00001C84       .text event_action__11daNpc_Co1_cFv */
bool daNpc_Co1_c::event_action() {
    bool ret;
    switch (mActNo) {
        case 0:
            ret = eMove_MDR_();
            break;
        case 1:
            ret = eMove_RED_LTR_();
            break;
        default:
            ret = true;
            break;
    }
    return ret;
}

/* 00001C84-00001D70       .text privateCut__11daNpc_Co1_cFi */
void daNpc_Co1_c::privateCut(int i_staffIdx) {
    static char* a_cut_tbl[] = { "ACTION" };
    if (i_staffIdx != -1) {
        mActionIndex = dComIfGp_evmng_getMyActIdx(i_staffIdx, a_cut_tbl, ARRAY_SIZE(a_cut_tbl), TRUE, 0);
        if (mActionIndex == -1) {
            dComIfGp_evmng_cutEnd(i_staffIdx);
        } else {
            if (dComIfGp_evmng_getIsAddvance(i_staffIdx)) {
                switch (mActionIndex) {
                    case 0:
                        event_actionInit(i_staffIdx);
                        break;
                }
            }
            bool action;
            switch (mActionIndex) {
                case 0:
                    action = event_action();
                    break;
                default:
                    action = true;
                    break;
            }
            if (action) {
                dComIfGp_evmng_cutEnd(i_staffIdx);
            }
        }
    }
}

/* 00001D70-00001D90       .text endEvent__11daNpc_Co1_cFv */
void daNpc_Co1_c::endEvent() {
    dComIfGp_event_reset();
    mAnmAtr = -1;
}

/* 00001D90-00001DC8       .text isEventEntry__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::isEventEntry() {
    return dComIfGp_evmng_getMyStaffId(mEventCut.getActorName());
}

/* 00001DC8-00001EC0       .text event_proc__11daNpc_Co1_cFi */
void daNpc_Co1_c::event_proc(int i_staffIdx) {
    if (dComIfGp_evmng_endCheck(mEventIdTable[mEventIdx])) {
        switch (mEventIdx) {
            case 0:
                dComIfGs_onEventBit(dSv_event_flag_c::UNK_0F04);
                setStt(4);
                break;
            case 1:
                dComIfGs_onEventBit(dSv_event_flag_c::UNK_1810);
                break;
            case 2:
                mTalkOrder = 1;
                break;
        }
        endEvent();
    } else {
        if (!mEventCut.cutProc()) {
            privateCut(i_staffIdx);
        }
        lookBack();
    }
}

/* 00001EC0-00001F6C       .text set_action__11daNpc_Co1_cFM11daNpc_Co1_cFPCvPvPv_iPv */
BOOL daNpc_Co1_c::set_action(ActionFunc i_action, void* i_param2) {
    if (mCurrActionFunc != i_action) {
        if (mCurrActionFunc) {
            mActionPhase = 9;
            (this->*mCurrActionFunc)(i_param2);
        }
        mCurrActionFunc = i_action;
        mActionPhase = 0;
        (this->*mCurrActionFunc)(i_param2);
    }
    return TRUE;
}

/* 00001F6C-00001FD4       .text setStt__11daNpc_Co1_cFSc */
void daNpc_Co1_c::setStt(s8 i_status) {
    mTimer = 0;
    mStatus = i_status;
    switch (mStatus) {
        case 1:
            break;
        case 2:
            mAnmAtr = -1;
            mLookBackState = 1;
            break;
        case 7:
            mLookBackState = 0;
            break;
    }
    setAnm();
}

/* 00001FD4-0000205C       .text wait_1__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::wait_1() {
    if (mTalkOrder == 1 || mTalkOrder >= 3) {
        return TRUE;
    }
    if (mbTalking) {
        if (chk_talk()) {
            mPrevStatus = 4;
            setStt(3);
        }
        return TRUE;
    }
    mTalkOrder = 2;
    return TRUE;
}

/* 0000205C-00002114       .text wait_2__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::wait_2() {
    if (mbTalking) {
        if (chk_talk()) {
            if (dNpc_chkLetterPassed()) {
                mPrevStatus = 7;
            } else {
                mPrevStatus = 4;
            }
            setStt(2);
        }
        return TRUE;
    }
    mTalkOrder = 2;
    if (mbAttention) {
        mTimer = 0x3C;
    }
    if (cLib_calcTimer(&mTimer)) {
        mLookBackState = 1;
    } else {
        mLookBackState = 0;
    }
    return TRUE;
}

/* 00002114-00002150       .text wakeup__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::wakeup() {
    if (mbMorfAnimStopped) {
        mPrevStatus = 4;
        setStt(2);
    }
    return TRUE;
}

/* 00002150-0000234C       .text talk_1__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::talk_1() {
    u8 ret = chk_partsNotMove();
    if (mTalkOrder == 1 || mTalkOrder >= 3) {
        return TRUE;
    }
    u8 letter_passed = dNpc_chkLetterPassed();
    if (letter_passed && !mbGotLetter && !dComIfGs_isEventBit(dSv_event_flag_c::UNK_0F04)) {
        if (mTalkOrder != 3) {
            mItemNo = dItemNo_NONE_e;
            mbTalking = false;
            endEvent();
            mTalkOrder = 3;
        }
        return TRUE;
    }
    talk(1);
    if (mpCurrMsg != NULL) {
        switch (mpCurrMsg->mStatus) {
            case fopMsgStts_MSG_DESTROYED_e:
                switch (mCurrMsgNo) {
                    case 0x1839:
                        dComIfGs_onEventBit(dSv_event_flag_c::UNK_0F08);
                        break;
                    case 0x1848:
                        dComIfGs_onEventBit(dSv_event_flag_c::UNK_0F04);
                        break;
                    case 0x1840:
                        mbGotLetter = 0;
                        break;
                }
                if (mItemNo == dItemNo_FATHER_LETTER_e) {
                    mTalkOrder = 5;
                    dComIfGp_evmng_CancelPresent();
                    dComIfGs_setReserveItemEmpty();
                    endEvent();
                    mbGotLetter = 1;
                } else {
                    setStt(mPrevStatus);
                    if (mPrevStatus != 7) {
                        mbTalking = false;
                        endEvent();
                    }
                }
                mItemNo = dItemNo_NONE_e;
                mTimer = 0x3C;
                break;
            case fopMsgStts_MSG_TYPING_e:
            case fopMsgStts_BOX_OPENING_e:
                if (mCurrMsgNo == 0x184B) {
                    mLookBackState = 0;
                }
                break;
        }
    }

    return ret;
}

/* 0000234C-000023BC       .text toru_1__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::toru_1() {
    if (mbTalking) {
        if (mItemNo == dItemNo_FATHER_LETTER_e) {
            mItemNo = dItemNo_NONE_e;
            setAnm_NUM(8, 1);
        }
        if (mbMorfAnimStopped) {
            setStt(6);
        }
    }
    return FALSE;
}

/* 000023BC-000023F8       .text read_1__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::read_1() {
    if (mbMorfAnimStopped) {
        mPrevStatus = 7;
        setStt(2);
    }
    return FALSE;
}

/* 000023F8-00002458       .text modoru__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::modoru() {
    if ((int)mpMorf->getFrame() == 0) {
        setStt(4);
        mbTalking = false;
        endEvent();
    }
    return TRUE;
}

/* 00002458-000025DC       .text wait_action1__11daNpc_Co1_cFPv */
BOOL daNpc_Co1_c::wait_action1(void*) {
    switch (mActionPhase) {
        case 0:
            if (dNpc_chkLetterPassed()) {
                setStt(4);
            } else {
                if (!dComIfGs_isEventBit(dSv_event_flag_c::UNK_1810)) {
                    mTalkOrder = 4;
                }
                setStt(1);
            }
            mPearlLight.mPos = current.pos;
            mPearlLight.mPower = 0.0f;
            dKy_plight_set(&mPearlLight);
            mActionPhase++;
            break;
        case 1:
        case 2:
        case 3:
            mbAttention = chkAttention();
            switch (mStatus) {
                case 1:
                    mbSetEyePos = wait_1();
                    break;
                case 2:
                    mbSetEyePos = talk_1();
                    break;
                case 3:
                    mbSetEyePos = wakeup();
                    break;
                case 4:
                    mbSetEyePos = wait_2();
                    break;
                case 5:
                    mbSetEyePos = toru_1();
                    break;
                case 6:
                    mbSetEyePos = read_1();
                    break;
                case 7:
                    mbSetEyePos = modoru();
                    break;
            }
            lookBack();
            break;
        case 9:
        default:
            break;
    }
    return TRUE;
}

/* 000025DC-0000271C       .text demo__11daNpc_Co1_cFv */
bool daNpc_Co1_c::demo() {

    if (demoActorID == 0) {
        if (mbInDemo) {
            mbInDemo = false;
        }
    } else {
        mbInDemo = true;
        dDemo_actor_c* demo_actor = dComIfGp_demo_getActor(demoActorID);
        if (m_hed_tex_pttrn) {
            mBlinkFrame += 1;
            if (mBlinkFrame >= m_hed_tex_pttrn->getFrameMax()) {
                mBlinkFrame = m_hed_tex_pttrn->getFrameMax();
            }
        }
        J3DAnmTexPattern* demopattern = demo_actor->getP_BtpData("Co");
        if (demopattern) {
            m_hed_tex_pttrn = demopattern;
            if (mBtpAnim.init(mpMorf->getModel()->getModelData(), m_hed_tex_pttrn, 1, 2, 1.0f, 0, -1, true, FALSE)) {
                mBtpNum = 7;
                mBlinkFrame = 0;
            }
        }
        dDemo_setDemoData(this, 0x6A, mpMorf, "Co");
    }
    return mbInDemo;
}

/* 0000271C-000027AC       .text shadowDraw__11daNpc_Co1_cFv */
void daNpc_Co1_c::shadowDraw() {
    cXyz local_18(current.pos.x, current.pos.y + 150.0f, current.pos.z);

    mShadowID = dComIfGd_setShadow(
        mShadowID,
        1,
        mpMorf->getModel(),
        &local_18,
        800.0f,
        40.0f,
        current.pos.y,
        mObjAcch.GetGroundH(),
        mObjAcch.m_gnd,
        &tevStr,
        0,
        1.0,
        dDlst_shadowControl_c::getSimpleTex()
    );
}

/* 000027AC-0000295C       .text _draw__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::_draw() {
    J3DModel* model = mpMorf->getModel();
    J3DModelData* modelData = model->getModelData();
    J3DModel* pearlModel = mpPearlMorf->getModel();
    J3DModelData* pearlModelData = pearlModel->getModelData();

    if (field_0x80D || field_0x811) {
        return TRUE;
    }

    g_env_light.settingTevStruct(TEV_TYPE_ACTOR, &current.pos, &tevStr);
    dKy_tevstr_c* tev = &tevStr;
    u8 alpha = l_HIO.mPearlAlpha;
    u8 delta = (u8)((255 - alpha) * mPearlPulse);
    tev->mLightObj.mInfo.mColor.r = delta + alpha;

    g_env_light.setLightTevColorType(model, tev);
    mBtpAnim.entry(modelData, mBlinkFrame);
    mpMorf->entryDL();
    modelData->getMaterialTable().removeTexNoAnimator(mBtpAnim.getBtpAnm());

    g_env_light.setLightTevColorType(pearlModel, &tevStr);
    mPearlBtkAnm.entry(pearlModelData, mPearlBtkFrame);
    mpPearlMorf->entryDL();
    pearlModelData->getMaterialTable().removeTexMtxAnimator(mPearlBtkAnm.getBtkAnm());

    if (mbDrawItem) {
        g_env_light.setLightTevColorType(mpItemModel, &tevStr);
        mDoExt_modelEntryDL(mpItemModel);
    }
    shadowDraw();
    dSnap_RegistFig(DSNAP_TYPE_NPC_AC1, this, 1.0f, 1.0f, 1.0f);

    // Debug:
    (GXColor){ 0xFF, 0x00, 0x00, 0x80 };
    (GXColor){ 0x00, 0x00, 0xFF, 0x80 };
    (GXColor){ 0x00, 0xFF, 0x00, 0x80 };

    return TRUE;
}

/* 0000295C-00002B08       .text _execute__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::_execute() {
    if (!mbRanExecute) {
        mInitialPos = current.pos;
        mInitialAngle = current.angle;
        mbRanExecute = true;
    }
    m_jnt.setParam(
        l_HIO.mMaxBackboneX,
        l_HIO.mMaxBackboneY,
        l_HIO.mMinBackboneX,
        l_HIO.mMinBackboneY,
        l_HIO.mMaxHeadX,
        l_HIO.mMaxHeadY,
        l_HIO.mMinHeadX,
        l_HIO.mMinHeadY,
        l_HIO.mMaxTurnStep
    );
    if (field_0x80D && demoActorID == 0) {
        return TRUE;
    }
    field_0x810 = 0;
    field_0x80D = 0;
    checkOrder();
    if (!demo()) {
        s32 staffIdx = -1;
        if (dComIfGp_event_runCheck() && eventInfo.checkCommandTalk() == 0) {
            staffIdx = isEventEntry();
        }
        if (staffIdx >= 0) {
            event_proc(staffIdx);
        } else {
            (this->*mCurrActionFunc)(NULL);
        }
        if (!field_0x810) {
            fopAcM_posMoveF(this, mStts.GetCCMoveP());
        }

        if (!mbSetShapeAngle) {
            shape_angle = current.angle;
        }
    }
    eventOrder();
    setMtx(false);
    if (!mbInDemo) {
        setCollision_SP_();
    }
    return TRUE;
}

/* 00002B08-00002B6C       .text _delete__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::_delete() {
    dComIfG_resDelete(&mPhase, "Co");
    dKy_plight_cut((LIGHT_INFLUENCE*)&mPearlLight);
#if VERSION > VERSION_DEMO
    if (heap != NULL)
#endif
    {
        if (mpMorf != NULL) {
            mpMorf->stopZelAnime();
        }
    }
#if VERSION == VERSION_DEMO
    l_HIO.removeHIO();
#endif
    return TRUE;
}

/* 00002B6C-00002B8C       .text CheckCreateHeap__FP10fopAc_ac_c */
static BOOL CheckCreateHeap(fopAc_ac_c* i_this) {
    return static_cast<daNpc_Co1_c*>(i_this)->CreateHeap();
}

/* 00002B8C-00002CAC       .text _create__11daNpc_Co1_cFv */
cPhs_State daNpc_Co1_c::_create() {
    fopAcM_ct_Retail(this, daNpc_Co1_c);
    static u32 a_size_tbl[] = { 0x272E0 };
    cPhs_State state = dComIfG_resLoad(&mPhase, "Co");
    if (state != cPhs_COMPLEATE_e) {
        return state;
    }
    u32 tmp = fopAcM_GetParam(this) & 0xFF;
    if (!charDecide(tmp)) {
        return cPhs_ERROR_e;
    }
#if VERSION == VERSION_DEMO
    l_HIO.entryHIO("コモリ");
    fopAcM_ct(this, daNpc_Co1_c);
#endif
    if (!fopAcM_entrySolidHeap(this, CheckCreateHeap, a_size_tbl[mType])) {
        return cPhs_ERROR_e;
    }

    fopAcM_SetMtx(this, mpMorf->getModel()->getBaseTRMtx());
    fopAcM_setCullSizeBox(this, -40.0, -20.0, -100.0, 40.0, 100.0, 60.0);

    if (!createInit()) {
        return cPhs_ERROR_e;
    }
    return state;
}

/* 00003150-000033C0       .text create_Anm__11daNpc_Co1_cFv */
J3DModelData* daNpc_Co1_c::create_Anm() {
    J3DModelData* a_mdl_dat = (J3DModelData*)dComIfG_getObjectIDRes("Co", dRes_ID_CO_BDL_CO_e);
    JUT_ASSERT(DEMO_SELECT(0x81C, 0x81F), a_mdl_dat != NULL);
    mpMorf = new mDoExt_McaMorf(
        a_mdl_dat,
        NULL,
        NULL,
        (J3DAnmTransform*)dComIfG_getObjectIDRes("Co", dRes_ID_CO_BCK_CO_WAIT01_e),
        J3DFrameCtrl::EMode_LOOP,
        1.0f,
        0,
        -1,
        TRUE,
        NULL,
        0x80000,
        0x11020022
    );
    if (mpMorf == NULL) {
        return NULL;
    } else if (mpMorf->getModel() == NULL) {
        mpMorf = NULL;
        return NULL;
    }

    m_hed_jnt_num = a_mdl_dat->getJointName()->getIndex("head");
    JUT_ASSERT(DEMO_SELECT(0x830, 0x833), m_hed_jnt_num >= 0);
    m_bbone_jnt_num = a_mdl_dat->getJointName()->getIndex("backbone");
    JUT_ASSERT(DEMO_SELECT(0x833, 0x836), m_bbone_jnt_num >= 0);
    m_hnd_R_jnt_num = a_mdl_dat->getJointName()->getIndex("handR");
    JUT_ASSERT(DEMO_SELECT(0x836, 0x839), m_hnd_R_jnt_num >= 0);
    return a_mdl_dat;
}

/* 000033C0-00003578       .text create_prl_Anm__11daNpc_Co1_cFv */
J3DModelData* daNpc_Co1_c::create_prl_Anm() {
    J3DModelData* a_mdl_dat = (J3DModelData*)dComIfG_getObjectIDRes("Co", dRes_ID_CO_BDL_CO_PEAL_e);
    JUT_ASSERT(DEMO_SELECT(0x845, 0x848), a_mdl_dat != NULL);
    mpPearlMorf = new mDoExt_McaMorf(
        a_mdl_dat,
        NULL,
        NULL,
        (J3DAnmTransform*)dComIfG_getObjectIDRes("Co", dRes_ID_CO_BCK_COPEAL_WAIT01_e),
        J3DFrameCtrl::EMode_LOOP,
        1.0f,
        0,
        -1,
        TRUE,
        NULL,
        0x80000,
        0x15021222
    );
    if (mpPearlMorf == NULL) {
        return NULL;
    } else if (mpPearlMorf->getModel() == NULL) {
        mpPearlMorf = NULL;
        return NULL;
    }

    m_prl_jnt_num = a_mdl_dat->getJointName()->getIndex("co_pearl");
    JUT_ASSERT(DEMO_SELECT(0x859, 0x85C), m_prl_jnt_num >= 0);
    return a_mdl_dat;
}

/* 00003578-00003634       .text create_itm_Mdl__11daNpc_Co1_cFv */
bool daNpc_Co1_c::create_itm_Mdl() {
    mpItemModel = NULL;
    J3DModelData* a_mdl_dat;
    a_mdl_dat = (J3DModelData*)dComIfG_getObjectIDRes("Co", dRes_ID_CO_BDL_CO_LETTER_e);
    JUT_ASSERT(DEMO_SELECT(0x86B, 0x86E), a_mdl_dat != NULL);
    mpItemModel = mDoExt_J3DModel__create(a_mdl_dat, 0x80000, 0x11000002);
    return true;
}

/* 00003634-000037C8       .text CreateHeap__11daNpc_Co1_cFv */
BOOL daNpc_Co1_c::CreateHeap() {
    J3DModelData* anm_model = create_Anm();
    if (!anm_model) {
        return FALSE;
    }
    mBtpNum = 6;
    if (!iniTexPttrnAnm(false)) {
        mpMorf = NULL;
        return FALSE;
    }
    J3DModelData* modeldat = create_prl_Anm();
    if (!modeldat) {
        mpMorf = NULL;
        return FALSE;
    }
    if (!setBtk(false)) {
        mpMorf = NULL;
        mpPearlMorf = NULL;
        return FALSE;
    }
    if (create_itm_Mdl()) {
        for (u16 i = 0; i < anm_model->getJointNum(); i++) {
            if ((i == m_hed_jnt_num) || (i == m_bbone_jnt_num)) {
                mpMorf->getModel()->getModelData()->getJointNodePointer(i)->setCallBack(nodeCallBack_Co1);
            }
        }
        mpMorf->getModel()->setUserArea((uintptr_t)this);
        mAcchCir.SetWall(30.0f, 40.0f);
        mObjAcch.Set(fopAcM_GetPosition_p(this), fopAcM_GetOldPosition_p(this), this, 1, &mAcchCir, fopAcM_GetSpeed_p(this), NULL, NULL);
        return TRUE;
    } else {
        mpMorf = NULL;
        mpPearlMorf = NULL;
        return FALSE;
    }
}

/* 000037C8-000037E8       .text daNpc_Co1_Create__FP10fopAc_ac_c */
static cPhs_State daNpc_Co1_Create(fopAc_ac_c* i_this) {
    return ((daNpc_Co1_c*)i_this)->_create();
}

/* 000037E8-00003808       .text daNpc_Co1_Delete__FP11daNpc_Co1_c */
static BOOL daNpc_Co1_Delete(daNpc_Co1_c* i_this) {
    return ((daNpc_Co1_c*)i_this)->_delete();
}

/* 00003808-00003828       .text daNpc_Co1_Execute__FP11daNpc_Co1_c */
static BOOL daNpc_Co1_Execute(daNpc_Co1_c* i_this) {
    return ((daNpc_Co1_c*)i_this)->_execute();
}

/* 00003828-00003848       .text daNpc_Co1_Draw__FP11daNpc_Co1_c */
static BOOL daNpc_Co1_Draw(daNpc_Co1_c* i_this) {
    return ((daNpc_Co1_c*)i_this)->_draw();
}

/* 00003848-00003850       .text daNpc_Co1_IsDelete__FP11daNpc_Co1_c */
static BOOL daNpc_Co1_IsDelete(daNpc_Co1_c*) {
    return TRUE;
}

static actor_method_class l_daNpc_Co1_Method = {
    (process_method_func)daNpc_Co1_Create,
    (process_method_func)daNpc_Co1_Delete,
    (process_method_func)daNpc_Co1_Execute,
    (process_method_func)daNpc_Co1_IsDelete,
    (process_method_func)daNpc_Co1_Draw,
};

actor_process_profile_definition g_profile_NPC_CO1 = {
    /* Layer ID     */ fpcLy_CURRENT_e,
    /* List ID      */ 0x0007,
    /* List Prio    */ fpcPi_CURRENT_e,
    /* Proc Name    */ fpcNm_NPC_CO1_e,
    /* Proc SubMtd  */ &g_fpcLf_Method.base,
    /* Size         */ sizeof(daNpc_Co1_c),
    /* Size Other   */ 0,
    /* Parameters   */ 0,
    /* Leaf SubMtd  */ &g_fopAc_Method.base,
    /* Draw Prio    */ fpcDwPi_NPC_CO1_e,
    /* Actor SubMtd */ &l_daNpc_Co1_Method,
    /* Status       */ 0x07 | fopAcStts_SHOWMAP_e | fopAcStts_NOCULLEXEC_e | fopAcStts_CULL_e | fopAcStts_UNK40000_e,
    /* Group        */ fopAc_NPC_e,
    /* Cull Type    */ fopAc_CULLBOX_CUSTOM_e,
};
