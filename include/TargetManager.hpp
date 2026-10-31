#pragma once

#include "test_frames.hpp"
#include "the_base.hpp"
#include "armor_type.hpp"
#include "spinning_type.hpp"
#include "algorithm"
#include "memory"
static int all_armor = 0;//全局常数使用static关键字
static int all_spin = 0;

namespace rm
{
    class TargetManager 
    {
    private:
        InputFrame next_frame;
        InputFrame suc_frame = {-1,-1,{}};
        Result _res = {false,suc_frame.frame_id,{},0,0,0,0};
        std::vector<std::shared_ptr<the_base>> all_targets;//智能指针防止new之后内存泄漏，不用unique——ptr因为不方便放入数组
        
    public:
        void get_frame(const InputFrame &a_frame);
        bool find_target();//找目标，顺便判断目标是否重复,与类型变化
        bool base_judge();//判断时间与帧id
        void update_suc();//改变suc_frame
        void change_res();//对将要输出的_res做更改
        Result onFrame(const InputFrame &frame);
    };
}