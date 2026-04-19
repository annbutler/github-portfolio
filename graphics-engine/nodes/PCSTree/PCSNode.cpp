//-----------------------------------------------------------------------------
// Copyright 2026, Ed Keenan, all rights reserved.
//----------------------------------------------------------------------------- 


#include "PCSNode.h"

namespace Azul
{
	// constructor
	PCSNode::PCSNode() : pParent(nullptr), pChild(nullptr), pNextSibling(nullptr), pPrevSibling(nullptr), pName("")
	{

	}

	// copy constructor
	PCSNode::PCSNode(const PCSNode &in)
	{
		SetParent(in.GetParent());
		SetChild(in.GetChild());
		SetNextSibling(in.GetNextSibling());
		SetPrevSibling(in.GetPrevSibling());
		in.GetName(pName, sizeof(pName));
	}

	// Specialize Constructor
	PCSNode::PCSNode(PCSNode *const pInParent, PCSNode *const pInChild, PCSNode *const pInNextSibling, PCSNode *const pInPrevSibling, const char *const pInName)
	{
		assert(pInParent != nullptr);
		SetParent(pInParent);

		assert(pInChild != nullptr);
		SetChild(pInChild);

		assert(pInNextSibling != nullptr);
		SetNextSibling(pInNextSibling);

		assert(pInPrevSibling != nullptr);
		SetPrevSibling(pInPrevSibling);

		assert(pInName != nullptr);
		SetName(pInName);
	}

	PCSNode::PCSNode(const char *const pInName)
	{
		pParent = nullptr;
		pChild = nullptr;
		pNextSibling = nullptr;
		pPrevSibling = nullptr;

		assert(pInName != nullptr);
		SetName(pInName);
	}

	// destructor
	PCSNode::~PCSNode()
	{

	}

	// assignment operator
	PCSNode &PCSNode::operator = (const PCSNode &in)
	{
		SetParent(in.GetParent());
		SetChild(in.GetChild());
		SetNextSibling(in.GetNextSibling());
		SetPrevSibling(in.GetPrevSibling());
		SetName(in.pName);
		return *this;
	}

	void PCSNode::SetParent(PCSNode *const pIn)
	{
		pParent = pIn;
	}

	void PCSNode::SetChild(PCSNode *const pIn)
	{
		pChild = pIn;
	}

	void PCSNode::SetNextSibling(PCSNode *const pIn)
	{
		pNextSibling = pIn;
	}

	void PCSNode::SetPrevSibling(PCSNode *const pIn)
	{
		pPrevSibling = pIn;
	}

	PCSNode *PCSNode::GetParent(void) const
	{
		return pParent;
	}

	PCSNode *PCSNode::GetChild(void) const
	{
		return pChild;
	}

	PCSNode *PCSNode::GetNextSibling(void) const
	{
		return pNextSibling;
	}

	PCSNode *PCSNode::GetPrevSibling(void) const
	{
		return pPrevSibling;
	}

	PCSNode::Code PCSNode::SetName(const char *const pInName)
	{
		if (pInName == nullptr) {
			return Code::FAIL_NULL_PTR;
		}

		memcpy(pName, pInName, sizeof(pName) - 1);
		return Code::SUCCESS;
	}

	PCSNode::Code PCSNode::GetName(char *const pOutBuffer, unsigned int sizeOutBuffer) const
	{
		if (pOutBuffer == nullptr) {
			return Code::FAIL_NULL_PTR;
		}

		memcpy(pOutBuffer, pName, sizeOutBuffer);
		pOutBuffer[sizeOutBuffer - 1] = '\0';
		return Code::SUCCESS;
	}

	void PCSNode::PrintNode() const
	{
		char buff[PCSNode::NAME_SIZE];
		this->GetName(buff, PCSNode::NAME_SIZE);
		Trace::out("(%s)", buff);
	}

	void PCSNode::PrintChildren() const
	{
		const PCSNode *currNode = pChild;

		Trace::out("|-->");
		while (currNode != nullptr) {
			currNode->PrintNode();
			Trace::out("<-->");
			currNode = currNode->GetNextSibling();
		}
	}

	void PCSNode::PrintSiblings() const
	{
		const PCSNode *currNode = this;

		while (currNode->pPrevSibling != nullptr) {
			currNode = currNode->pPrevSibling;
		}

		while (currNode != nullptr) {
			Trace::out("<-->");
			currNode->PrintNode();
			currNode = currNode->GetNextSibling();
		}
	}

	int PCSNode::GetNumSiblings() const
	{
		const PCSNode *currNode = this;
		
		while(currNode->pPrevSibling != nullptr) {
			currNode = currNode->pPrevSibling;
		}

		int count = 0;
		while (currNode != nullptr) {
			count++;
			currNode = currNode->pNextSibling;
		}

		return count;
	}

	int PCSNode::GetNumChildren() const
	{
		const PCSNode *currNode = pChild;
		int count = 0;

		while (currNode != nullptr) {
			count++;
			currNode = currNode->pNextSibling;
		}

		return count;
	}

}

// ---  End of File ---
