#pragma once


#include <string>
#include <sstream>

#include "struct.h"




static inline std::string to_string(const CTSConfig* bean )
{
    std::stringstream ss;
    ss << "m_status" << bean->m_status << ", "
        << "m_stockCode:" << bean->m_stockCode << ", "
        << "m_stockName:" << bean-> m_stockName << ", "
        << "m_maxAmount:" << bean-> m_maxAmount << ", "
        << "m_maxTimes:" << bean-> m_maxTimes << ", "
        << "m_copyStrategy:" << bean-> m_copyStrategy << ", "
        << "m_boardStrategy:" << bean-> m_boardStrategy << ", "
        << "m_boardAmount:" << bean-> m_boardAmount << ", "
        << "m_boardMinVolume:" << bean-> m_boardMinVolume << ", "
        << "m_sweepStrategy:" << bean-> m_sweepStrategy << ", "
        << "m_sweepAmount:" << bean-> m_sweepAmount << ", "
        << "m_sweepBuy1Price:" << bean-> m_sweepBuy1Price << ", "
        << "m_cancelStrategy:" << bean-> m_cancelStrategy << ", "
        << "m_cancelAmount:" << bean-> m_cancelAmount << ", "
        << "m_cancelDelay:" << bean-> m_cancelDelay << ", "
        << "m_cancelTimeout:" << bean-> m_cancelTimeout << ", "
        << "m_cancelDropPercent:" << bean-> m_cancelDropPercent << ", "
        << "m_cancelMinVolume:" << bean-> m_cancelMinVolume << ", "
        << "m_delayTime:" << bean-> m_delayTime << ", "
        << "m_condition1:" << bean-> m_condition1 << ", "
        << "m_condition1Time:" << bean-> m_condition1Time << ", "
        << "m_condition1Percent:" << bean-> m_condition1Percent << ", "
        << "m_condition2:" << bean-> m_condition2 << ", "
        << "m_condition2Amount:" << bean-> m_condition2Amount << ", "
        << "m_condition3:" << bean-> m_condition3 << ", ";

    return ss.str( );
}

static inline std::string to_string(const CTSActionData* bean )
{
    std::stringstream ss;
    ss << "symbol:" << bean->symbol << ", "
        << "action:" << bean->action << ", ";

    return ss.str( );
}
