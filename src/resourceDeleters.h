/**
 * @file
 * @brief Defines unique-pointer deleters for wolf rendering resources.
 */
#pragma once
#include "../wolf/wolf.h"
#include <memory>

/** @brief Releases a texture through its reference-counted manager. */
struct TextureDeleter
{
    void operator()(wolf::Texture *texture) const
    {
        if (texture)
        {
            wolf::TextureManager::DestroyTexture(texture);
        }
    }
};

/** @brief Releases a program through its reference-counted manager. */
struct ProgramDeleter
{
    void operator()(wolf::Program *program) const
    {
        if (program)
        {
            wolf::ProgramManager::DestroyProgram(program);
        }
    }
};

/** @brief Releases a buffer through the buffer manager. */
struct BufferDeleter
{
    void operator()(wolf::VertexBuffer *buffer) const
    {
        if (buffer)
        {
            wolf::BufferManager::DestroyBuffer(buffer);
        }
    }
};

/** @brief Deletes a vertex declaration directly. */
struct VertexDeclarationDeleter
{
    void operator()(wolf::VertexDeclaration *declaration) const
    {
        delete declaration;
    }
};

using TextureHandle = std::unique_ptr<wolf::Texture, TextureDeleter>;
using ProgramHandle = std::unique_ptr<wolf::Program, ProgramDeleter>;
using BufferHandle = std::unique_ptr<wolf::VertexBuffer, BufferDeleter>;
using VertexDeclarationHandle = std::unique_ptr<wolf::VertexDeclaration, VertexDeclarationDeleter>;