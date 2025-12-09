#ifndef __CPU_PRED_TWO_LEVEL_BTB_HH__
#define __CPU_PRED_TWO_LEVEL_BTB_HH__

#include "base/cache/associative_cache.hh"
#include "cpu/pred/btb.hh"
#include "cpu/pred/btb_entry.hh"
#include "params/TwoLevelBTB.hh"

namespace gem5::branch_prediction
{


class TwoLevelBTB : public BranchTargetBuffer
{
  public:
    TwoLevelBTB(const TwoLevelBTBParams &params);

    void memInvalidate() override;
    bool valid(ThreadID tid, Addr instPC) override;
    
    const BTBLookupResult lookup(ThreadID tid, Addr instPC,
                                      BranchType type = BranchType::NoBranch) override;
    
    void update(ThreadID tid, Addr instPC, const PCStateBase &target_pc,
                BranchType type = BranchType::NoBranch,
                StaticInstPtr inst = nullptr) override;
    
    const StaticInstPtr getInst(ThreadID tid, Addr instPC) override;
   

  private:
    BTBEntry *findL1Entry(Addr instPC, ThreadID tid);
    
    BTBEntry *findL2Entry(Addr instPC, ThreadID tid);

    AssociativeCache<BTBEntry> l1btb;
    
    AssociativeCache<BTBEntry> l2btb;
    
    const Cycles l1Latency;
    const Cycles l2Latency;

};
} // namespace gem5::branch_prediction

#endif // __CPU_PRED_TWO_LEVEL_BTB_HH__