package com.nifty.master.entity;

import java.time.Instant;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.GeneratedValue;
import jakarta.persistence.GenerationType;
import jakarta.persistence.Id;
import jakarta.persistence.PrePersist;
import jakarta.persistence.Table;

@Entity
@Table(name = "chunks")
public class ChunkMetadata {
    
    @Id
    @Column(name = "chunk_id")
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    private Long id;

    @Column(name = "chunk_hash", nullable = false, unique = true)
    private String chunkHash;

    @Column(name = "chunk_size", nullable = false)
    private Integer chunkSize;

    @Column(name = "ref_count", nullable = false)
    private Long refCount;

    @Column(name = "created_at", nullable = false)
    private Instant createdAt;

    @PrePersist
    protected void onCreate(){
        this.createdAt = Instant.now();
    }

    public String getChunkHash() {
        return chunkHash;
    }

    public Integer getChunkSize() {
        return chunkSize;
    }
    
    public Long getRefCount() {
        return refCount;
    }

    public Instant getCreatedAt() {
        return createdAt;
    }

    public void setChunkHash(String chunkHash) {
        this.chunkHash = chunkHash;
    }

    public void setChunkSize(Integer chunkSize) {
        this.chunkSize = chunkSize;
    }

    public void setRefCount(Long refCount) {
        this.refCount = refCount;
    }
}
