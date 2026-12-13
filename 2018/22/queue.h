#if !defined(QUEUE_H)
#define QUEUE_H

struct queue
{
    void *Elements;
    u32 ElementSize;
    u32 Capacity;
    u32 HeadIndex;
    u32 TailIndex;
};

inline queue
CreateQueue(memory_arena *Arena, u32 Capacity, u32 ElementSize)
{
    queue Result;
    Result.Elements = PushSize_(Arena, ElementSize * Capacity);
    Result.ElementSize = ElementSize;
    Result.Capacity = Capacity;
    Result.HeadIndex = 0;
    Result.TailIndex = 0;
    return(Result);
}

inline b32
IsEmpty(queue *Queue)
{
    b32 Result = (Queue->HeadIndex == Queue->TailIndex);
    return(Result);
}

inline void
Enqueue(queue *Queue, void *SourceInit)
{
    u8 *Source = (u8 *)SourceInit;
    u8 *Dest = (u8 *)Queue->Elements + Queue->TailIndex*Queue->ElementSize;
    for(u32 ByteIndex = 0;
        ByteIndex < Queue->ElementSize;
        ++ByteIndex)
    {
        Dest[ByteIndex] = Source[ByteIndex];
    }
    ++Queue->TailIndex;
    if(Queue->TailIndex == Queue->Capacity)
    {
        Queue->TailIndex = 0;
    }
    Assert(!IsEmpty(Queue));
}

inline void
Dequeue(queue *Queue, void *DestInit)
{
    Assert(!IsEmpty(Queue));
    u8 *Dest = (u8 *)DestInit;
    u8 *Source = (u8 *)Queue->Elements + Queue->HeadIndex*Queue->ElementSize;
    for(u32 ByteIndex = 0;
        ByteIndex < Queue->ElementSize;
        ++ByteIndex)
    {
        Dest[ByteIndex] = Source[ByteIndex];
    }
    Queue->HeadIndex++;
    if(Queue->HeadIndex == Queue->Capacity)
    {
        Queue->HeadIndex = 0;
    }
}

#endif
