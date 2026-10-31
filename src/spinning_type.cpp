#include "spinning_type.hpp"
namespace rm
{
    spinning_type::spinning_type(int base_id,TargetType _armor) : the_base(base_id , _armor)
    {};
    bool spinning_type::track()//我想在这里计数，lost超过10，返回true，然后在targetmanager里把这个指针清空，然后判断指针指向的数目是否为0，为零就把数组里给清除
        {
            int i = add();
            if(i >= sp_lostline)
            {
                clear_shot();
                if(get_cnt() >= delete_line)
                {
                    return true;
                }
            }   
            return false;
        };
}