package com.aurelia.ai.data

import android.content.Context
import androidx.room.*
import kotlinx.coroutines.flow.Flow

@Entity(tableName = "messages")
data class ChatMessage(@PrimaryKey(autoGenerate = true) val id: Long = 0, val chatId: String, val role: String, val text: String, val createdAt: Long = System.currentTimeMillis())

@Entity(tableName = "chats")
data class ChatSession(@PrimaryKey val id: String, val title: String, val updatedAt: Long = System.currentTimeMillis())

@Dao interface ChatDao {
    @Query("SELECT * FROM chats ORDER BY updatedAt DESC") fun chats(): Flow<List<ChatSession>>
    @Query("SELECT * FROM messages WHERE chatId = :chatId ORDER BY createdAt ASC") fun messages(chatId: String): Flow<List<ChatMessage>>
    @Insert(onConflict = OnConflictStrategy.REPLACE) suspend fun putChat(chat: ChatSession)
    @Insert suspend fun addMessage(message: ChatMessage)
    @Query("DELETE FROM messages WHERE chatId = :chatId") suspend fun clearMessages(chatId: String)
    @Query("DELETE FROM chats WHERE id = :chatId") suspend fun deleteChat(chatId: String)
    @Query("DELETE FROM messages") suspend fun deleteAllMessages()
    @Query("DELETE FROM chats") suspend fun deleteAllChats()
}

@Database(entities = [ChatMessage::class, ChatSession::class], version = 1, exportSchema = false)
abstract class AureliaDatabase : RoomDatabase() {
    abstract fun chatDao(): ChatDao
    companion object {
        @Volatile private var INSTANCE: AureliaDatabase? = null
        fun get(context: Context): AureliaDatabase = INSTANCE ?: synchronized(this) {
            INSTANCE ?: Room.databaseBuilder(context.applicationContext, AureliaDatabase::class.java, "aurelia-local.db").build().also { INSTANCE = it }
        }
    }
}
