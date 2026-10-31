#pragma once

#include "test_frames.hpp"
#include "cmath"

static int ar_lostline = 3;//普通类的阈值
static int sp_lostline = 5;//旋转类的阈值
static int delete_line = 10;

namespace rm
{
    class the_base
    {
    private:
        int base_id;
        TargetType _armor;
        TargetStatus _status = rm::TargetStatus::TRACK;
        Observation _see;
        Observation last_see;
        TargetSnapshot _pre;
        double last_time = -1;
        int lost_cnt = 0;

    public:
        the_base(int base_id,TargetType _armor);//构造函数
        virtual ~the_base();

        void update(Observation _see , double t_ns);//更新变量，计算速度
        void compute (double dt);

        //获取某个值
        TargetSnapshot get_shot();
        TargetStatus get_status();
        TargetType get_armor();
        int get_base_id();
        int get_cnt();
        
        virtual bool track() {return false;}; 
        //下方函数都是为了lost和track状态服务
        void clear_shot();//数据清零
        int add();//丢失++
        void c0();//丢失计数清零
    };
}