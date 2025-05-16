/*
 * Copyright (c) 2025 REDS institute of the HEIG-VD
 * All rights reserved
 *
 * The license below extends only to copyright in the software and shall
 * not be construed as granting a license to any other intellectual
 * property including but not limited to intellectual property relating
 * to a hardware implementation of the functionality of the software
 * licensed hereunder.  You may use the software subject to the license
 * terms below provided that you ensure that this notice is replicated
 * unmodified and in its entirety in all distributions of the software,
 * modified or unmodified, in source code or in binary form.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met: redistributions of source code must retain the above copyright
 * notice, this list of conditions and the following disclaimer;
 * redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution;
 * neither the name of the copyright holders nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "dev/pci/p2p_device.hh"

#include "dev/pci/pcireg.h"
#include "params/PciToPciDevice.hh"

namespace gem5
{

PciToPciDevice::PciToPciDevice(const Params &p) : PciType1Device(p)
{}

void
PciToPciDevice::setUpstream(PciUpstream *upstream)
{
    this->upstream = upstream;
}

void
PciToPciDevice::init()
{
    fatal_if(!upstream, "No upstream set for this PCI to PCI bridge\n");
}

PciBusNum
PciToPciDevice::getSecondaryBus()
{
    return config().secondaryBusNum;
}

PciBusNum
PciToPciDevice::getSubordinateBus()
{
    return config().subordinateBusNum;
}

Tick
PciToPciDevice::writeDevice(PacketPtr pkt)
{
    return 0;
}

Tick
PciToPciDevice::readDevice(PacketPtr pkt)
{
    return 0;
}

Tick
PciToPciDevice::writeConfig(PacketPtr pkt)
{
    Tick tick = PciType1Device::writeConfig(pkt);

    auto offset = pkt->getAddr() & PCI_CONFIG_SIZE;

    // All downstream devices need to update their address ranges when
    // secondary bus number has changed.
    if ((offset <= PCI1_SEC_BUS_NUM &&
         PCI1_SEC_BUS_NUM < (offset + pkt->getSize())) ||
        (offset <= PCI1_SUB_BUS_NUM &&
         PCI1_SUB_BUS_NUM < (offset + pkt->getSize()))) {
        upstream->sendBusChange();
    }

    return tick;
}

} // namespace gem5
