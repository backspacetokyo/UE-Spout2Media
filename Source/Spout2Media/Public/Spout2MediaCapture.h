// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MediaCapture.h"
#include "Spout2MediaOutput.h"

#include <atomic>

#include "Spout2MediaCapture.generated.h"

UCLASS(BlueprintType)
class SPOUT2MEDIA_API USpout2MediaCapture
	: public UMediaCapture
{
	GENERATED_UCLASS_BODY()

	struct FSpoutSenderContext;
	TSharedPtr<FSpoutSenderContext> Context;

public:
	virtual bool HasFinishedProcessing() const override;
	
protected:
	virtual bool ValidateMediaOutput() const override;

	virtual bool InitializeCapture() override;
	
	virtual bool UpdateSceneViewportImpl(TSharedPtr<FSceneViewport>& InSceneViewport) override;
	virtual bool UpdateRenderTargetImpl(UTextureRenderTarget2D* InRenderTarget) override { return false; }
	
	virtual void StopCaptureImpl(bool bAllowPendingFrameToBeProcess) override;

	virtual bool ShouldCaptureRHIResource() const override { return true; }

#if ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION >= 4
	virtual void OnRHIResourceCaptured_RenderingThread(FRHICommandListImmediate& RHICmdList, const FCaptureBaseData& InBaseData, TSharedPtr<FMediaCaptureUserData, ESPMode::ThreadSafe> InUserData, FTextureRHIRef InTexture) override;
#else
	virtual void OnRHIResourceCaptured_RenderingThread(const FCaptureBaseData& InBaseData, TSharedPtr<FMediaCaptureUserData, ESPMode::ThreadSafe> InUserData, FTextureRHIRef InTexture) override;
#endif

#if ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION >= 5
	virtual void LockDMATexture_RenderThread(FTextureRHIRef InTexture) override;
	virtual void UnlockDMATexture_RenderThread(FTextureRHIRef InTexture) override;
	virtual void WaitForGPU(FRHITexture* InRHITexture) override;
#endif

private:

#if ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION >= 5
	struct FTextureFenceState
	{
		FGPUFenceRHIRef Fence;
		bool bArmed = false;
		bool bFencePending = false;
	};

	FCriticalSection TextureFencesLock;
	TMap<FRHITexture*, FTextureFenceState> TextureFences;
	std::atomic<bool> bStopWaiting{ false };
#endif

	bool InitSpout(USpout2MediaOutput* Output);
	bool DisposeSpout();
};
