#ifndef DEJAVIS_UI_YUV420P10LECONVERTER_H
#define DEJAVIS_UI_YUV420P10LECONVERTER_H

#include "../YUVConverter.h"

class YUV420P10LEConverter : public IYUVConverter {
public:
    const char* name() const override { return "YUV420P10LE"; }
    bool supports(int fmt) const override { return fmt == AV_PIX_FMT_YUV420P10LE; }

    bool init(VulkanContext* ctx) override;
    void shutdown() override;

    std::unique_ptr<IConverterSlot>
        createSlot(uint32_t w, uint32_t h, const OutputBinding& out) override;
    void destroySlot(IConverterSlot* slot) override;

    bool uploadFrame(IConverterSlot* slot, AVFrame* f) override;
    bool uploadNDIFrame(IConverterSlot* slot, const NDIlib_video_frame_v2_t& v) override { return false; }

    void recordDispatch(VkCommandBuffer cmd, IConverterSlot* slot,
                        const FrameMetadata& meta,
                        VkImageLayout& outCurrentLayout) override;

private:
    VulkanContext*        m_ctx            = nullptr;
    VkDescriptorSetLayout m_setLayout      = VK_NULL_HANDLE;
    VkPipelineLayout      m_pipelineLayout = VK_NULL_HANDLE;
    VkPipeline            m_pipeline       = VK_NULL_HANDLE;
};


#endif //DEJAVIS_UI_YUV420P10LECONVERTER_H