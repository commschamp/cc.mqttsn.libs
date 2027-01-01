//
// Copyright 2016 - 2026 (C). Alex Robenko. All rights reserved.
//
// SPDX-License-Identifier: MPL-2.0
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.

#pragma once

#include <array>
#include <algorithm>

#include "cc_mqttsn_gateway/Gateway.h"
#include "cc_mqttsn/Message.h"
#include "cc_mqttsn/frame/Frame.h"

namespace cc_mqttsn_gateway
{

class GatewayImpl
{
public:
    using NextTickProgramReqCb = Gateway::NextTickProgramReqCb;
    using SendDataReqCb = Gateway::SendDataReqCb;

    using Message =
        cc_mqttsn::Message<
            comms::option::app::IdInfoInterface,
            comms::option::app::WriteIterator<std::uint8_t*>,
            comms::option::app::LengthInfoInterface
        >;

    using AdvertiseMsg = cc_mqttsn::message::Advertise<Message>;
    using AllMsgs = std::tuple<AdvertiseMsg>;
    using ProtStack = cc_mqttsn::frame::Frame<Message, AllMsgs>;

    template <typename TFunc>
    void setNextTickProgramReqCb(TFunc&& func)
    {
        m_tickProgramCb = std::forward<TFunc>(func);
    }

    template <typename TFunc>
    void setSendDataReqCb(TFunc&& func)
    {
        m_sendDataCb = std::forward<TFunc>(func);
    }

    GatewayImpl() = default;
    ~GatewayImpl() = default;

    void setAdvertisePeriod(std::uint16_t value)
    {
        m_advertisePeriod = value;
        refresh();
    }

    std::uint16_t getAdvertisePeriod() const
    {
        return m_advertisePeriod;
    }

    void setGatewayId(std::uint8_t value)
    {
        m_gwId = value;
        refresh();
    }

    std::uint8_t getGatewayId() const
    {
        return m_gwId;
    }

    bool start();
    void stop();
    void tick();

private:

    void refresh();
    void sendAndReprogram();

    static const std::size_t AdvertiseLength = 5;

    NextTickProgramReqCb m_tickProgramCb;
    SendDataReqCb m_sendDataCb;
    std::uint16_t m_advertisePeriod = 0;
    std::uint8_t m_gwId = 0;
    bool m_running = false;
    std::array<std::uint8_t, AdvertiseLength> m_outputData;
    ProtStack m_protStack;
};

}  // namespace cc_mqttsn_gateway
