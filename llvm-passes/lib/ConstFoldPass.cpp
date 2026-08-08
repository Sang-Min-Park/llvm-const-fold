//===-- ConstFoldPass.cpp --------------------------------------------------===//
// Copyright (C) 2020  Luigi D. C. Soares, Augusto Dias Noronha
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.
//===----------------------------------------------------------------------===//
///
/// \file
/// This file contains the implementation of the ConstFoldPass, which uses
/// ConstFoldAnalysis to get all the constant-only add instructions and replace
/// their uses by their final values.
///
//===----------------------------------------------------------------------===//

#include "ConstFold.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/PassManager.h"
#include "llvm/IR/Constants.h"

using namespace llvm;

namespace constfold {
void ReplaceInstWithConstant(BinaryOperator *BO) {
    assert(BO->getOpcode() == Instruction::BinaryOps::Add || BO->getOpcode() == Instruction::BinaryOps::Mul);
    auto Fst = cast<ConstantInt>(BO->getOperand(0));
    auto Snd = cast<ConstantInt>(BO->getOperand(1));
    auto Result = ConstantExpr::get(BO->getOpcode(), Fst, Snd); 
    //Constant *Result = nullptr;
    //if (BO->getOpcode() == Instruction::BinaryOps::Add)
    //   Result = ConstantExpr::getAdd(Fst, Snd);
    //else
    //   Result = ConstantExpr::getMul(Fst, Snd);    
    BO->replaceAllUsesWith(Result);
    BO->eraseFromParent();
}

PreservedAnalyses ConstFoldPass::run(Function &F, FunctionAnalysisManager &FAM) {
    auto &FoldInsts = FAM.getResult<ConstFoldAnalysis>(F);
    for (auto BO : FoldInsts) ReplaceInstWithConstant(BO);
    auto PA = PreservedAnalyses::all();
    PA.abandon<ConstFoldAnalysis>();
    return PA;
}
} // namespace constfold
