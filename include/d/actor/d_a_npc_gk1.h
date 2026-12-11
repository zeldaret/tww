#ifndef D_A_NPC_GK1_H
#define D_A_NPC_GK1_H

#include "d/d_npc.h"
#include "f_op/f_op_actor.h"

class J3DNode;

class daNpc_Gk1_c : public fopNpc_npc_c {
public:
    struct anm_prm_c {
        /* 0x00 */ s8 mAnmNum;
        /* 0x01 */ s8 mBtpNum;
        /* 0x02 */ s16 field_0x02;
        /* 0x04 */ f32 mMorf;
        /* 0x08 */ f32 mSpeed;
        /* 0x0C */ int mLoopMode;
    };

    typedef BOOL (daNpc_Gk1_c::*ActionFunc)(void*);

    void _nodeCB_Head(J3DNode*, J3DModel*);
    void _nodeCB_Neck(J3DNode*, J3DModel*);
    void _nodeCB_BackBone(J3DNode*, J3DModel*);
    void init_GK1_0();
    bool createInit();
    void play_animation();
    void setMtx(bool);
    void bckResID(int);
    void btpResID(int);
    void setBtp(s8, bool);
    bool init_texPttrnAnm(s8, bool);
    void play_btp_anm();
    void setAnm_anm(anm_prm_c*);
    void setAnm();
    void chngAnmTag();
    void ctrlAnmTag();
    void chngAnmAtr(u8);
    void ctrlAnmAtr();
    void setAnm_ATR();
    void anmAtr(u16);
    u16 next_msgStatus(u32*);
    u32 getMsg_GK1_0();
    u32 getMsg();
    void eventOrder();
    void checkOrder();
    void chk_talk();
    void chk_parts_notMov();
    void searchByID(fpc_ProcID, int*);
    void lookBack();
    void chkAttention();
    void setAttention(bool);
    bool decideType(int);
    void privateCut(int);
    void endEvent();
    BOOL isEventEntry();
    void event_proc(int);
    void set_action(ActionFunc, void*);
    void setStt(s8);
    void chk_attn();
    void wait_1();
    void talk_1();
    void wait_action1(void*);
    bool demo();
    void shadowDraw();
    BOOL _draw();
    BOOL _execute();
    BOOL _delete();
    cPhs_State _create();
    BOOL bodyCreateHeap();
    BOOL itemCreateHeap();
    BOOL hat_CreateHeap();
    BOOL CreateHeap();

public:
    /* 0x6C4 */ request_of_phase_process_class mPhs;
    /* 0x6CC */ s8 m_hed_jnt_num;
    /* 0x6CD */ s8 m_bbone_jnt_num;
    /* 0x6CE */ s8 m_nck_jnt_num;
    /* 0x6CF */ u8 field_0x6CF[0x6D0 - 0x6CF];
    /* 0x6D0 */ J3DModel* field_0x6D0;
    /* 0x6D4 */ J3DModel* field_0x6D4;
    /* 0x6D8 */ char mArcName[4];
    /* 0x6DC */ u32 field_0x6DC;
    /* 0x6E0 */ mDoExt_btpAnm field_0x6E0;
    /* 0x6F4 */ u8 field_0x6F4;
    /* 0x6F5 */ u8 field_0x6F5[0x6F6 - 0x6F5];
    /* 0x6F6 */ s16 field_0x6F6;
    /* 0x6F8 */ ActionFunc mCurrActionFunc;
    /* 0x704 */ u8 field_0x704[0x708 - 0x704];
    /* 0x708 */ fpc_ProcID field_0x708;
    /* 0x70C */ u8 field_0x70C[0x714 - 0x70C];
    /* 0x714 */ cXyz field_0x714;
    /* 0x720 */ csXyz field_0x720;
    /* 0x726 */ csXyz field_0x726;
    /* 0x72C */ u8 field_0x72C[0x734 - 0x72C];
    /* 0x734 */ cXyz field_0x734;
    /* 0x740 */ cXyz field_0x740;
    /* 0x74C */ u8 field_0x74C[0x758 - 0x74C];
    /* 0x758 */ cXyz field_0x758;
    /* 0x764 */ u8 field_0x764[0x770 - 0x764];
    /* 0x770 */ f32 field_0x770;
    /* 0x774 */ u8 field_0x774[0x778 - 0x774];
    /* 0x778 */ s16 field_0x778;
    /* 0x77A */ s16 field_0x77A;
    /* 0x77C */ s16 field_0x77C;
    /* 0x77E */ u8 field_0x77E[0x780 - 0x77E];
    /* 0x780 */ int field_0x780;
    /* 0x784 */ s16 field_0x784;
    /* 0x786 */ s16 field_0x786;
    /* 0x788 */ u8 field_0x788[0x790 - 0x788];
    /* 0x790 */ s16 field_0x790;
    /* 0x792 */ u8 field_0x792[0x79A - 0x792];
    /* 0x79A */ s16 field_0x79A;
    /* 0x79C */ u8 field_0x79C;
    /* 0x79D */ u8 field_0x79D;
    /* 0x79E */ u8 field_0x79E;
    /* 0x79F */ bool mStateIsComplete;
    /* 0x7A0 */ u8 field_0x7A0;
    /* 0x7A1 */ u8 field_0x7A1;
    /* 0x7A2 */ u8 field_0x7A2;
    /* 0x7A3 */ u8 field_0x7A3;
    /* 0x7A4 */ u8 field_0x7A4;
    /* 0x7A5 */ u8 field_0x7A5;
    /* 0x7A6 */ u8 field_0x7A6;
    /* 0x7A7 */ u8 field_0x7A7;
    /* 0x7A8 */ u8 field_0x7A8;
    /* 0x7A9 */ u8 field_0x7A9;
    /* 0x7AA */ u8 field_0x7AA;
    /* 0x7AB */ u8 field_0x7AB;
    /* 0x7AC */ s8 field_0x7AC;
    /* 0x7AD */ s8 field_0x7AD;
    /* 0x7AE */ s8 field_0x7AE;
    /* 0x7AF */ s8 field_0x7AF;
    /* 0x7B0 */ s8 field_0x7B0;
    /* 0x7B1 */ s8 field_0x7B1;
    /* 0x7B2 */ s8 field_0x7B2;
    /* 0x7B3 */ s8 field_0x7B3;
    /* 0x7B4 */ s8 field_0x7B4;
    /* 0x7B5 */ s8 field_0x7B5;
    /* 0x7B6 */ u8 field_0x7B6[0x7B8 - 0x7B6];
}; // Size: 0x7B8

#endif /* D_A_NPC_GK1_H */
