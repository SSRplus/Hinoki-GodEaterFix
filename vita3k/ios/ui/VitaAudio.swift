// Vita3K emulator project
// Copyright (C) 2026 Vita3K team
// SPDX-License-Identifier: GPL-2.0-or-later

import AVFoundation
import UIKit

/// Real PS Vita interface sounds bundled with Hinoki as AAC files converted from the original Vita
/// audio. They are one-shot players mixed with the home music; the generated synthesizer is never
/// used for these menu sounds. Source and credits: ios/assets/audio/README.md.
@MainActor
final class VitaSFX {
    enum Event: String, CaseIterable {
        case itemTap = "item-tap"
        case launchApp = "launch-app"
        case iconSpin = "icon-spin"
        case editMode = "edit-mode"
        case exitEditMode = "exit-edit-mode"
        case pageSwipe = "page-swipe"
        case returnHome = "return-home"
    }

    static let shared = VitaSFX()

    private var pools: [Event: [AVAudioPlayer]] = [:]
    private var lastPlayed: [Event: TimeInterval] = [:]
    private var enabled = true

    private init() {
        refreshSetting()
    }

    /// Reads Settings > Music > PS Vita interface sounds. Nil (a fresh install) means on.
    func refreshSetting() {
        enabled = UserDefaults.standard.object(forKey: "v3k.sfxEnabled") as? Bool ?? true
    }

    private var volume: Float {
        let value = UserDefaults.standard.object(forKey: "v3k.sfxVolume") as? Double ?? 0.9
        return Float(min(max(value, 0), 1))
    }

    /// Plays one of the real Vita interface sounds. Safe to call from buttons and layout changes.
    func play(_ event: Event) {
        guard enabled, UIApplication.shared.applicationState == .active else { return }
        let now = ProcessInfo.processInfo.systemUptime
        // Ignore accidental double triggers (e.g. a press and a page change together)
        if let last = lastPlayed[event], now - last < 0.035 { return }
        lastPlayed[event] = now

        guard let url = Bundle.main.url(forResource: event.rawValue, withExtension: "m4a") else { return }
        configureSession()
        var pool = pools[event] ?? []
        let player: AVAudioPlayer
        if let idle = pool.first(where: { !$0.isPlaying }) {
            player = idle
        } else if pool.count < 5, let fresh = try? AVAudioPlayer(contentsOf: url) {
            fresh.prepareToPlay()
            pool.append(fresh)
            player = fresh
        } else if let oldest = pool.first {
            player = oldest
        } else {
            return
        }
        pools[event] = pool
        player.volume = volume * (event == .itemTap ? 0.8 : 1.0)
        player.currentTime = 0
        _ = player.play()
    }

    /// The UI shares the same playback/mix-with-others session as the home music, so a sound effect
    /// never pauses Spotify or the player's own music.
    private func configureSession() {
        let session = AVAudioSession.sharedInstance()
        if session.category != .playback || !session.categoryOptions.contains(.mixWithOthers) {
            try? session.setCategory(.playback, mode: .default, options: [.mixWithOthers])
        }
        try? session.setActive(true)
    }
}
