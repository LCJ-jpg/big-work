#include <the_base.hpp>
namespace rm
{
    the_base::the_base(int base_id,TargetType _armor)
    {
        this->base_id = base_id;
        this->_armor = _armor;
        _pre.id = base_id;
        _pre.type = _armor;
        _pre.status = _status;
        _pre.missed_count = 0;
        _pre.velocity_x = 0; _pre.velocity_y = 0; _pre.angular_velocity = 0;
        _pre.predicted_x = 0; _pre.predicted_y = 0; _pre.predicted_angle = 0;
    }
    the_base::~the_base() = default;
    void the_base::update(Observation _see , double t_ns)
    {//前面只是更新               
        this->last_see = this->_see;
        this->_see = _see;
        _status = rm::TargetStatus::TRACK; 
        _pre.status = _status;
        _pre.x = _see.x;
        _pre.y = _see.y;
        _pre.angle = _see.angle;  
             
        //这里在有上次观测后才会开始计算 
        double dt_obs;
        if(last_time >= 0)
        {
            dt_obs = ( t_ns - last_time ) / 1e9;
            _pre.velocity_x = (_pre.x - last_see.x)/dt_obs;
            _pre.velocity_y = (_pre.y - last_see.y)/dt_obs;
            _pre.angular_velocity = (_pre.angle - last_see.angle)/dt_obs;
        }
        last_time = t_ns;
        c0();
    }
    void the_base::compute (double dt)//输入观测时间，//这个函数叫预测函数更好
    {
        if(_pre.missed_count == 0)
        {
            this->_pre.predicted_x = this->_pre.velocity_x * dt + this->_pre.x;
            this->_pre.predicted_y = this->_pre.velocity_y * dt + this->_pre.y;
            this->_pre.predicted_angle = this->_pre.angle + dt * this->_pre.angular_velocity;
        }
        else
        {
            this->_pre.predicted_x += this->_pre.velocity_x * dt;
            this->_pre.predicted_y += this->_pre.velocity_y * dt;
            _pre.angle += _pre.angular_velocity * dt;
            this->_pre.predicted_angle = _pre.angle + dt * this->_pre.angular_velocity;
        }
    }
    //返回值
    TargetSnapshot the_base::get_shot()
    {
        return _pre;
    }
    TargetStatus the_base::get_status()
    {
        return _status;
    }
    TargetType the_base::get_armor()
    {
        return the_base::_armor;
    }
    int the_base::get_base_id()
    {
        return base_id;
    }
    int the_base::get_cnt()
    {
        return lost_cnt;
    }


    void the_base::clear_shot()
    {
        _pre.x = 0.0; 
        _pre.y = 0.0;
        _pre.velocity_x = 0.0;
        _pre.velocity_y = 0.0;
        _pre.predicted_x = 0.0;
        _pre.predicted_y = 0.0;
        _pre.angle = 0.0;
        _pre.angular_velocity = 0.0;
        _pre.predicted_angle = 0.0;
        this->_status = rm::TargetStatus::LOST;
        _pre.status = this->_status;
        last_time = -1; 
        lost_cnt++;
    }
    int the_base::add()//丢失++
    {
        _pre.missed_count++;
        return _pre.missed_count;
    }
    void the_base::c0()//丢失计数清零
    {
        _pre.missed_count = 0;
        lost_cnt = 0;
    }
}