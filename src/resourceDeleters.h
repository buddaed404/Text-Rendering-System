/**
 * @file
 * @brief Defines unique-pointer deleters for wolf rendering resources.
 */
#pragma once
#include "../wolf/wolf.h"
#include <memory>

namespace text_rendering
{
namespace detail
{

/** @brief Releases a texture through its reference-counted manager. */
struct TextureDeleter
{
    void operator()(wolf::Texture *pTexture) const
    {
        if (pTexture)
        {
            wolf::TextureManager::DestroyTexture(pTexture);
        }
    }
};

/** @brief Releases a program through its reference-counted manager. */
struct ProgramDeleter
{
    void operator()(wolf::Program *pProgram) const
    {
        if (pProgram)
        {
            wolf::ProgramManager::DestroyProgram(pProgram);
        }
    }
};

/** @brief Releases a buffer through the buffer manager. */
struct BufferDeleter
{
    void operator()(wolf::VertexBuffer *pBuffer) const
    {
        if (pBuffer)
        {
            wolf::BufferManager::DestroyBuffer(pBuffer);
        }
    }
};

}
}
