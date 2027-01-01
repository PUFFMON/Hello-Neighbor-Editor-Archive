// FGuiNode (not reflected in the original, size 0x60): the node of the canvas HUDs' trees (Framework/GuiElements.h
// has the other elements). The position of a node is in its parent's space, scaled by the parent's scale; a parent
// deletes the children it owns.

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
	// The bounds of the node's own content in its space (none: Min > Max)
	virtual FVector2D OnGetMin() const;
	virtual FVector2D OnGetMax() const;

	// The node and its children: drawn while visible, ticked while active (the children first, the last one first)
	void Draw(AHUD* HUD);
	void Tick(float DeltaTime);
	void Add(FGuiNode* pNode);
	void Remove(FGuiNode* pNode);
	// The bounds become fixed to the current ones
	void FixBounds();

	// The bounds of the node's own content (bFixedBounds: the fixed bounds)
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
	// The bounds of the node and its children in the node's space, scaled (bFixedBounds: the fixed bounds)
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
	// The same in the parent's space
	FVector2D GetGlobalMin() const;
	float GetGlobalMinX() const;
	float GetGlobalMinY() const;
	FVector2D GetGlobalMax() const;
	float GetGlobalMaxX() const;
	float GetGlobalMaxY() const;
	FVector2D GetGlobalCenter() const;
	float GetGlobalCenterX() const;
	float GetGlobalCenterY() const;
	// The position and the rotation on the screen
	FVector2D GetAbsolute() const;
	float GetAbsoluteX() const;
	float GetAbsoluteY() const;
	float GetAbsoluteYaw() const;
	// Whether a point of the screen is strictly inside the node's bounds
	bool IsCursorOver(const FVector2D& Point) const;

	void SetPosition(const FVector2D& Position);
	// Degrees, 0 - 360
	void SetRotation(float Rotation);
	void SetScale(float Scale);

	float fOpacity;   // 0x8
	FVector2D vPosition;   // 0xC
	FVector2D vScale;   // 0x14
	TArray<FGuiNode*> Children;   // 0x20
	FGuiNode* pParent;   // 0x30
	FVector2D vFixedMin;   // 0x38
	FVector2D vFixedMax;   // 0x40
	FLinearColor Color;   // 0x48
	// Degrees
	float fRotation;   // 0x58
	bool bFixedBounds;   // 0x5C
	bool bVisible;   // 0x5D
	bool bActive;   // 0x5E
	bool bOwnedByParent;   // 0x5F
};
