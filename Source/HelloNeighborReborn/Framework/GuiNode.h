#pragma once

#include "HNTypes.h"

class AHUD;

class HELLONEIGHBORREBORN_API FGuiNode
{
public:
	FGuiNode();
	virtual ~FGuiNode();

	virtual void OnDraw(AHUD* HUD);
	virtual void OnTick(float DeltaTime);
	virtual FVector2D OnGetMin() const;
	virtual FVector2D OnGetMax() const;

	void Draw(AHUD* HUD);
	void Tick(float DeltaTime);
	void Add(FGuiNode* pNode);
	void Remove(FGuiNode* pNode);
	void FixBounds();

	FVector2D GetLocalMin() const;
	float GetLocalMinX() const;
	float GetLocalMinY() const;
	FVector2D GetLocalMax() const;
	float GetLocalMaxX() const;
	float GetLocalMaxY() const;
	FVector2D GetLocalCenter() const;
	float GetLocalCenterX() const;
	float GetLocalCenterY() const;
	FVector2D GetLocalSize() const;
	float GetLocalSizeX() const;
	float GetLocalSizeY() const;
	FVector2D GetMin() const;
	float GetMinX() const;
	float GetMinY() const;
	FVector2D GetMax() const;
	float GetMaxX() const;
	float GetMaxY() const;
	FVector2D GetCenter() const;
	float GetCenterX() const;
	float GetCenterY() const;
	FVector2D GetSize() const;
	float GetSizeX() const;
	float GetSizeY() const;
	FVector2D GetGlobalMin() const;
	float GetGlobalMinX() const;
	float GetGlobalMinY() const;
	FVector2D GetGlobalMax() const;
	float GetGlobalMaxX() const;
	float GetGlobalMaxY() const;
	FVector2D GetGlobalCenter() const;
	float GetGlobalCenterX() const;
	float GetGlobalCenterY() const;
	FVector2D GetAbsolute() const;
	float GetAbsoluteX() const;
	float GetAbsoluteY() const;
	float GetAbsoluteYaw() const;
	bool IsCursorOver(const FVector2D& Point) const;

	void SetPosition(const FVector2D& Position);
	void SetRotation(float Rotation);
	void SetScale(float Scale);

	float fOpacity;
	FVector2D vPosition;
	FVector2D vScale;
	TArray<FGuiNode*> Children;
	FGuiNode* pParent;
	FVector2D vFixedMin;
	FVector2D vFixedMax;
	FLinearColor Color;
	float fRotation;
	bool bFixedBounds;
	bool bVisible;
	bool bActive;
	bool bOwnedByParent;
};
