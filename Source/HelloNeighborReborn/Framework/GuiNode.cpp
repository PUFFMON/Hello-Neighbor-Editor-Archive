#include "HelloNeighborReborn.h"
#include "Framework/GuiNode.h"

FGuiNode::FGuiNode()
	: fOpacity(1.0f)
	, vPosition(FVector2D::ZeroVector)
	, vScale(1.0f, 1.0f)
	, pParent(NULL)
	, Color(1.0f, 1.0f, 1.0f, 1.0f)
	, fRotation(0.0f)
	, bFixedBounds(false)
	, bVisible(true)
	, bActive(true)
	, bOwnedByParent(true)
{
}

FGuiNode::~FGuiNode()
{
	for (int32 i = 0; i < Children.Num(); i++)
	{
		if (Children[i]->bOwnedByParent && Children[i])
		{
			delete Children[i];
		}
	}
}

void FGuiNode::OnDraw(AHUD* HUD)
{
}

void FGuiNode::OnTick(float DeltaTime)
{
}

FVector2D FGuiNode::OnGetMin() const
{
	return FVector2D(MAX_FLT, MAX_FLT);
}

FVector2D FGuiNode::OnGetMax() const
{
	return FVector2D(-MAX_FLT, -MAX_FLT);
}

void FGuiNode::Draw(AHUD* HUD)
{
	if (bVisible)
	{
		OnDraw(HUD);
		for (int32 i = 0; i < Children.Num(); i++)
		{
			Children[i]->Draw(HUD);
		}
	}
}

void FGuiNode::Tick(float DeltaTime)
{
	if (bActive)
	{
		for (int32 i = Children.Num() - 1; i >= 0; i--)
		{
			Children[i]->Tick(DeltaTime);
		}
		OnTick(DeltaTime);
	}
}

// A child is deleted with its parent while bOwnedByParent
void FGuiNode::Add(FGuiNode* pNode)
{
	check(pNode->pParent == NULL);
	pNode->pParent = this;
	Children.Add(pNode);
}

void FGuiNode::Remove(FGuiNode* pNode)
{
	check(pNode->pParent == this);
	pNode->pParent = NULL;
	Children.Remove(pNode);
}

void FGuiNode::FixBounds()
{
	vFixedMax = GetMax();
	vFixedMin = GetMin();
	bFixedBounds = true;
}

FVector2D FGuiNode::GetLocalMin() const
{
	return FVector2D(GetLocalMinX(), GetLocalMinY());
}

float FGuiNode::GetLocalMinX() const
{
	return bFixedBounds ? vFixedMin.X : OnGetMin().X;
}

float FGuiNode::GetLocalMinY() const
{
	return bFixedBounds ? vFixedMin.Y : OnGetMin().Y;
}

FVector2D FGuiNode::GetLocalMax() const
{
	return FVector2D(GetLocalMaxX(), GetLocalMaxY());
}

float FGuiNode::GetLocalMaxX() const
{
	return bFixedBounds ? vFixedMax.X : OnGetMax().X;
}

float FGuiNode::GetLocalMaxY() const
{
	return bFixedBounds ? vFixedMax.Y : OnGetMax().Y;
}

FVector2D FGuiNode::GetLocalCenter() const
{
	return (GetLocalMax() + GetLocalMin()) * 0.5f;
}

float FGuiNode::GetLocalCenterX() const
{
	const float fMax = GetLocalMaxX();
	const float fMin = GetLocalMinX();
	return (fMin + fMax) * 0.5f;
}

float FGuiNode::GetLocalCenterY() const
{
	const float fMax = GetLocalMaxY();
	const float fMin = GetLocalMinY();
	return (fMin + fMax) * 0.5f;
}

FVector2D FGuiNode::GetLocalSize() const
{
	return GetLocalMax() - GetLocalMin();
}

float FGuiNode::GetLocalSizeX() const
{
	return GetLocalMaxX() - GetLocalMinX();
}

float FGuiNode::GetLocalSizeY() const
{
	return GetLocalMaxY() - GetLocalMinY();
}

FVector2D FGuiNode::GetMin() const
{
	return FVector2D(GetMinX(), GetMinY());
}

float FGuiNode::GetMinX() const
{
	if (bFixedBounds)
	{
		return vFixedMin.X * vScale.X;
	}
	float fResult = OnGetMin().X;
	for (int32 i = 0; i < Children.Num(); i++)
	{
		if (Children[i]->GetMinX() + Children[i]->vPosition.X < fResult)
		{
			fResult = Children[i]->GetMinX() + Children[i]->vPosition.X;
		}
	}
	return fResult * vScale.X;
}

float FGuiNode::GetMinY() const
{
	if (bFixedBounds)
	{
		return vFixedMin.Y * vScale.Y;
	}
	float fResult = OnGetMin().Y;
	for (int32 i = 0; i < Children.Num(); i++)
	{
		if (Children[i]->GetMinY() + Children[i]->vPosition.Y < fResult)
		{
			fResult = Children[i]->GetMinY() + Children[i]->vPosition.Y;
		}
	}
	return fResult * vScale.Y;
}

FVector2D FGuiNode::GetMax() const
{
	return FVector2D(GetMaxX(), GetMaxY());
}

float FGuiNode::GetMaxX() const
{
	if (bFixedBounds)
	{
		return vFixedMax.X * vScale.X;
	}
	float fResult = OnGetMax().X;
	for (int32 i = 0; i < Children.Num(); i++)
	{
		if (fResult < Children[i]->GetMaxX() + Children[i]->vPosition.X)
		{
			fResult = Children[i]->GetMaxX() + Children[i]->vPosition.X;
		}
	}
	return fResult * vScale.X;
}

float FGuiNode::GetMaxY() const
{
	if (bFixedBounds)
	{
		return vFixedMax.Y * vScale.Y;
	}
	float fResult = OnGetMax().Y;
	for (int32 i = 0; i < Children.Num(); i++)
	{
		if (fResult < Children[i]->GetMaxY() + Children[i]->vPosition.Y)
		{
			fResult = Children[i]->GetMaxY() + Children[i]->vPosition.Y;
		}
	}
	return fResult * vScale.Y;
}

FVector2D FGuiNode::GetCenter() const
{
	return (GetMax() + GetMin()) * 0.5f;
}

float FGuiNode::GetCenterX() const
{
	return GetMinX() * 0.5f + GetMaxX() * 0.5f;
}

float FGuiNode::GetCenterY() const
{
	return GetMinY() * 0.5f + GetMaxY() * 0.5f;
}

FVector2D FGuiNode::GetSize() const
{
	return GetMax() - GetMin();
}

float FGuiNode::GetSizeX() const
{
	return GetMaxX() - GetMinX();
}

float FGuiNode::GetSizeY() const
{
	return GetMaxY() - GetMinY();
}

FVector2D FGuiNode::GetGlobalMin() const
{
	return GetMin() + vPosition;
}

float FGuiNode::GetGlobalMinX() const
{
	return GetMinX() + vPosition.X;
}

float FGuiNode::GetGlobalMinY() const
{
	return GetMinY() + vPosition.Y;
}

FVector2D FGuiNode::GetGlobalMax() const
{
	return GetMax() + vPosition;
}

float FGuiNode::GetGlobalMaxX() const
{
	return GetMaxX() + vPosition.X;
}

float FGuiNode::GetGlobalMaxY() const
{
	return GetMaxY() + vPosition.Y;
}

FVector2D FGuiNode::GetGlobalCenter() const
{
	return GetCenter() + vPosition;
}

float FGuiNode::GetGlobalCenterX() const
{
	return GetCenterX() + vPosition.X;
}

float FGuiNode::GetGlobalCenterY() const
{
	return GetCenterY() + vPosition.Y;
}

FVector2D FGuiNode::GetAbsolute() const
{
	return FVector2D(GetAbsoluteX(), GetAbsoluteY());
}

float FGuiNode::GetAbsoluteX() const
{
	if (pParent)
	{
		return vPosition.X * pParent->vScale.X + pParent->GetAbsoluteX();
	}
	return vPosition.X;
}

float FGuiNode::GetAbsoluteY() const
{
	if (pParent)
	{
		return vPosition.Y * pParent->vScale.Y + pParent->GetAbsoluteY();
	}
	return vPosition.Y;
}

float FGuiNode::GetAbsoluteYaw() const
{
	if (pParent)
	{
		return fmodf(pParent->GetAbsoluteYaw() + fRotation, 360.0f);
	}
	return fRotation;
}

bool FGuiNode::IsCursorOver(const FVector2D& Point) const
{
	const FVector2D vSize = GetSize();
	const FVector2D vMin = GetAbsolute() + GetMin();
	return Point.X > vMin.X && Point.X < vMin.X + vSize.X && Point.Y > vMin.Y && Point.Y < vMin.Y + vSize.Y;
}

void FGuiNode::SetPosition(const FVector2D& Position)
{
	vPosition = Position;
}

void FGuiNode::SetRotation(float Rotation)
{
	fRotation = fmodf(Rotation, 360.0f);
}

void FGuiNode::SetScale(float Scale)
{
	vScale = FVector2D(Scale, Scale);
}
