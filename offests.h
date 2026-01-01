#pragma once

static std::string RealGetNameFromFName(int key)
{
    uint32_t ChunkOffset = (uint32_t)((int)(key) >> 16);
    uint16_t NameOffset = (uint16_t)key;

    uint64_t NamePoolChunk = read<uint64_t>(globals::imagebase + 0xC67DF00 + (8 * ChunkOffset) + 16) + (unsigned int)(4 * NameOffset); //((ChunkOffset + 2) * 8) ERROR_NAME_SIZE_EXCEEDED
    uint16_t nameEntry = read<uint16_t>(NamePoolChunk);

    int nameLength = nameEntry >> 6;
    char buff[1024];
    if ((uint32_t)nameLength)
    {
        for (int x = 0; x < nameLength; ++x)
        {
            buff[x] = read<char>(NamePoolChunk + 4 + x);
        }
        char* v2 = buff; // rbx
        unsigned int v4 = nameLength;
        unsigned int v5; // eax
        int v6; // eax
        int v7; // ecx
        unsigned int v8; // kr00_4
        __int64 v9; // ecx

        v5 = 0;
        v6 = read<unsigned int>(globals::imagebase + 0xC543318) >> 5;
        if (v4)
        {
            do
            {
                v7 = *v2++;
                v6 += v5 + 96;
                ++v5;
                *(v2 - 1) = (16 * v7) | (v6 ^ (v7 >> 4)) & 0xF;
            } while (v5 < v4);
        }
        buff[nameLength] = '\0';
        return std::string(buff);
    }
    else
    {
        return "";
    }
}

static std::string GetNameFromFName(int key)
{
    uint32_t ChunkOffset = (uint32_t)((int)(key) >> 16);
    uint16_t NameOffset = (uint16_t)key;

    uint64_t NamePoolChunk = read<uint64_t>(globals::imagebase + 0xC67DF00 + (8 * ChunkOffset) + 16) + (unsigned int)(4 * NameOffset); //((ChunkOffset + 2) * 8) ERROR_NAME_SIZE_EXCEEDED
    if (read<uint16_t>(NamePoolChunk) < 64)
    {
        auto a1 = read<DWORD>(NamePoolChunk + 4);
        return RealGetNameFromFName(a1);
    }
    else
    {
        return RealGetNameFromFName(key);
    }
}