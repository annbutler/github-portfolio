//-----------------------------------------------------------------------------
// Copyright 2026, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 

#include "PCSTree.h"
#include "PCSNode.h"

namespace Azul
{

	// constructor
	PCSTree::PCSTree() : pRoot(nullptr)
	{
		mInfo = Info();
		mInfo.currNumNodes = 0;
		mInfo.currNumLevels = 0;
		mInfo.maxNumNodes = 0;
		mInfo.maxNumLevels = 0;
	};

	// destructor
	PCSTree::~PCSTree()
	{
		pRoot = nullptr;
	};


	// get Root
	PCSNode * PCSTree::GetRoot() const
	{
		return pRoot;
	}


	// insert
	void PCSTree::Insert(PCSNode * const pInNode, PCSNode * const pParent)
	{
		assert(pInNode != nullptr);
		
		if (pParent == nullptr) {
			pRoot = pInNode;
		}
		else {
			if (pParent->GetChild() == nullptr) {
				pParent->SetChild(pInNode);
				pInNode->SetParent(pParent);
				
			}
			else {
				PCSNode* tempChild = pParent->GetChild();
				pInNode->SetNextSibling(tempChild);
				tempChild->SetPrevSibling(pInNode);
				pInNode->SetParent(pParent);
				pParent->SetChild(pInNode);
			}
		}

		mInfo.currNumNodes++;
		mInfo.maxNumNodes++;	
	}


	// Remove
	void PCSTree::Remove(PCSNode * const pInNode)
	{
		if (pInNode == nullptr)
			return;

		PCSNode* child = pInNode->GetChild();
		while (child != nullptr) {
			PCSNode *nextChild = child->GetNextSibling();
			Remove(child);
			child = nextChild;
		}

		if (pInNode == pRoot) {
			pRoot = nullptr;
		}

		PCSNode *prevNode = pInNode->GetPrevSibling();
		PCSNode *nextNode = pInNode->GetNextSibling();
		PCSNode *parentNode = pInNode->GetParent();

		if (prevNode != nullptr && nextNode != nullptr) {
			prevNode->SetNextSibling(nextNode);
			nextNode->SetPrevSibling(prevNode);
		}
		else if(prevNode == nullptr && nextNode != nullptr){
			parentNode->SetChild(nextNode);
			nextNode->SetPrevSibling(nullptr);
		}
		else if(prevNode != nullptr && nextNode == nullptr) {
			prevNode->SetNextSibling(nullptr);
		}
		else {
			if (parentNode != nullptr)
				parentNode->SetChild(nullptr);
		}

		pInNode->SetParent(nullptr);
		pInNode->SetChild(nullptr);
		pInNode->SetNextSibling(nullptr);
		pInNode->SetPrevSibling(nullptr);

	}

	// get tree info
	void PCSTree::GetInfo(Info & info)
	{
		mInfo.currNumLevels = 0;
		mInfo.currNumNodes = 0; 

		GetInfoHelper(pRoot, 1);

		if (mInfo.currNumNodes > mInfo.maxNumNodes)
			mInfo.maxNumNodes = mInfo.currNumNodes;

		if (mInfo.currNumLevels > mInfo.maxNumLevels)
			mInfo.maxNumLevels = mInfo.currNumLevels;

		info = mInfo;
	}

	void PCSTree::Print() const
	{
		if (pRoot == nullptr)
			return;

		pRoot->PrintNode();
		Trace::out("\n");

		bool isLastNode[32] = { false };

		PCSNode *child = pRoot->GetChild();
		while (child != nullptr) {
			isLastNode[1] = (child->GetNextSibling() == nullptr);
			PrintHelper(child, 1, isLastNode);
			child = child->GetNextSibling();			
		}

	}

	void PCSTree::PrintHelper(PCSNode *pInNode, int level, bool* isLastNode) 
	{
		if (pInNode == nullptr)
			return;

		for (int i = 1; i < level; i++) {
			if (isLastNode[i])
				Trace::out("\t");
			else
				Trace::out("|\t");
		}
			
		Trace::out("|-->");
		pInNode->PrintNode();
		Trace::out("\n");

		PCSNode *child = pInNode->GetChild();
		while (child != nullptr) {
			isLastNode[level + 1] = (child->GetNextSibling() == nullptr);
			PrintHelper(child, level + 1, isLastNode);
			child = child->GetNextSibling();
		}
	}

	void PCSTree::GetInfoHelper(PCSNode* pInNode, int level) 
	{
		if (pInNode == nullptr)
			return;

		mInfo.currNumNodes++;

		if (level > mInfo.currNumLevels)
			mInfo.currNumLevels = level;

		PCSNode *child = pInNode->GetChild();
		while (child != nullptr) {
			GetInfoHelper(child, level + 1);
			child = child->GetNextSibling();
		}
	}
}

// ---  End of File ---
