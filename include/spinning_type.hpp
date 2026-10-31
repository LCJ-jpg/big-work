#pragma once

#include "test_frames.hpp"
#include "the_base.hpp"

namespace rm
{
    class spinning_type : public the_base
    {
    public :
        spinning_type(int base_id,TargetType _armor);
        bool track();//我想在这里计数，lost超过5，返回true，然后在targetmanager里把这个指针清空，然后判断指针指向的数目是否为0，为零就把数组里给清除
    };
}